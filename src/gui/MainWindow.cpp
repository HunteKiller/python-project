#include "MainWindow.h"
#include "MatrixInputWidget.h"

#include <QApplication>
#include <QComboBox>
#include <QDockWidget>
#include <QDoubleSpinBox>
#include <QFileDialog>
#include <QGridLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QLabel>
#include <QMainWindow>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QSplitter>
#include <QStatusBar>
#include <QTableWidget>
#include <QVBoxLayout>

#include <cmath>
#include <sstream>

#include "../solver/Matrix.h"
#include "../solver/LinearSolver.h"
#include "../solver/GaussianElimination.h"
#include "../solver/LUDecomposition.h"
#include "../solver/IterativeSolver.h"
#include "../utils/Utils.h"

using solver::Matrix;

namespace {
QString methodToString(int index) {
    switch (index) {
        case 0: return "Гаусс (частичный выбор)";
        case 1: return "LU (LUP)";
        case 2: return "Якоби";
        case 3: return "Зейдель";
        default: return "Неизвестно";
    }
}
}

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    buildUi();
    connectSignals();
    statusBar()->showMessage("Готово");
}

MainWindow::~MainWindow() = default;

void MainWindow::buildUi() {
    setWindowTitle("СЛАУ Калькулятор");
    resize(1100, 720);

    auto* central = new QWidget(this);
    auto* mainLayout = new QGridLayout(central);

    // Left: matrix input
    matrixInputWidget = new MatrixInputWidget(this);

    // Right: controls and output
    auto* rightPanel = new QWidget(this);
    auto* rightLayout = new QVBoxLayout(rightPanel);

    auto* methodGroup = new QGroupBox("Метод решения", rightPanel);
    auto* methodLayout = new QGridLayout(methodGroup);
    methodCombo = new QComboBox(methodGroup);
    methodCombo->addItems({
        "Гаусс (частичный выбор)",
        "LU (LUP)",
        "Якоби",
        "Зейдель"
    });

    tolSpin = new QDoubleSpinBox(methodGroup);
    tolSpin->setDecimals(12);
    tolSpin->setRange(1e-15, 1.0);
    tolSpin->setSingleStep(1e-3);
    tolSpin->setValue(1e-8);

    maxIterSpin = new QSpinBox(methodGroup);
    maxIterSpin->setRange(1, 1'000'000);
    maxIterSpin->setValue(10000);

    methodLayout->addWidget(new QLabel("Метод:"), 0, 0);
    methodLayout->addWidget(methodCombo, 0, 1);
    methodLayout->addWidget(new QLabel("Погрешность (eps):"), 1, 0);
    methodLayout->addWidget(tolSpin, 1, 1);
    methodLayout->addWidget(new QLabel("Макс. итераций:"), 2, 0);
    methodLayout->addWidget(maxIterSpin, 2, 1);
    methodGroup->setLayout(methodLayout);

    auto* actionsGroup = new QGroupBox("Действия", rightPanel);
    auto* actionsLayout = new QGridLayout(actionsGroup);
    solveButton = new QPushButton("Решить", actionsGroup);
    loadButton = new QPushButton("Загрузить...", actionsGroup);
    saveButton = new QPushButton("Сохранить...", actionsGroup);
    randomButton = new QPushButton("Случайная матрица", actionsGroup);

    actionsLayout->addWidget(solveButton, 0, 0, 1, 2);
    actionsLayout->addWidget(loadButton, 1, 0);
    actionsLayout->addWidget(saveButton, 1, 1);
    actionsLayout->addWidget(randomButton, 2, 0, 1, 2);
    actionsGroup->setLayout(actionsLayout);

    auto* solutionGroup = new QGroupBox("Решение x", rightPanel);
    auto* solutionLayout = new QVBoxLayout(solutionGroup);
    solutionTable = new QTableWidget(solutionGroup);
    solutionTable->setColumnCount(1);
    solutionTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    solutionTable->setHorizontalHeaderLabels({"x"});
    solutionLayout->addWidget(solutionTable);
    solutionGroup->setLayout(solutionLayout);

    auto* logGroup = new QGroupBox("Журнал", rightPanel);
    auto* logLayout = new QVBoxLayout(logGroup);
    logArea = new QPlainTextEdit(logGroup);
    logArea->setReadOnly(true);
    logLayout->addWidget(logArea);
    logGroup->setLayout(logLayout);

    rightLayout->addWidget(methodGroup);
    rightLayout->addWidget(actionsGroup);
    rightLayout->addWidget(solutionGroup, 1);
    rightLayout->addWidget(logGroup, 2);

    mainLayout->addWidget(matrixInputWidget, 0, 0, 2, 1);
    mainLayout->addWidget(rightPanel, 0, 1, 2, 1);
    mainLayout->setColumnStretch(0, 3);
    mainLayout->setColumnStretch(1, 2);

    setCentralWidget(central);
}

void MainWindow::connectSignals() {
    connect(solveButton, &QPushButton::clicked, this, &MainWindow::onSolveClicked);
    connect(loadButton, &QPushButton::clicked, this, &MainWindow::onLoadFromFile);
    connect(saveButton, &QPushButton::clicked, this, &MainWindow::onSaveToFile);
    connect(randomButton, &QPushButton::clicked, this, &MainWindow::onRandomize);
}

void MainWindow::appendLog(const QString& text) {
    logArea->appendPlainText(text);
}

void MainWindow::displaySolution(const std::vector<double>& x, double residualNorm, int iterations, bool converged) {
    const int n = static_cast<int>(x.size());
    solutionTable->setRowCount(n);

    for (int i = 0; i < n; ++i) {
        auto* item = new QTableWidgetItem(QString::number(x[i], 'g', 12));
        solutionTable->setItem(i, 0, item);
    }

    appendLog(QString("Невязка ||Ax-b||_inf = %1").arg(residualNorm, 0, 'g', 12));
    if (iterations >= 0) {
        appendLog(QString("Итераций: %1").arg(iterations));
        appendLog(converged ? "Сходимость достигнута" : "Сходимость не достигнута");
    }
}

void MainWindow::onSolveClicked() {
    Matrix A;
    std::vector<double> b;

    QString err;
    if (!matrixInputWidget->readMatrixAndVector(A, b, err)) {
        QMessageBox::warning(this, "Ошибка", err);
        return;
    }

    const int methodIndex = methodCombo->currentIndex();
    const double eps = tolSpin->value();
    const int maxIter = maxIterSpin->value();

    std::unique_ptr<solver::LinearSolver> solver;
    if (methodIndex == 0) solver = std::make_unique<solver::GaussianEliminationSolver>();
    else if (methodIndex == 1) solver = std::make_unique<solver::LUSolver>();
    else if (methodIndex == 2) solver = std::make_unique<solver::JacobiSolver>(eps, maxIter);
    else if (methodIndex == 3) solver = std::make_unique<solver::GaussSeidelSolver>(eps, maxIter);

    std::vector<double> x;
    std::string error;
    int iterations = -1;
    bool converged = true;

    const auto start = utils::nowSteady();
    bool ok = solver->solve(A, b, x, error, iterations, converged);
    const auto ms = utils::msSince(start);

    appendLog("Метод: " + methodToString(methodIndex));
    appendLog(QString("Размерность: %1").arg(static_cast<int>(A.size())));

    if (!ok) {
        appendLog("Ошибка: " + QString::fromStdString(error));
        QMessageBox::critical(this, "Не удалось решить", QString::fromStdString(error));
        return;
    }

    const double res = A.residualInfNorm(x, b);
    displaySolution(x, res, iterations, converged);
    appendLog(QString("Время: %1 мс").arg(ms));
    statusBar()->showMessage("Готово");
}

void MainWindow::onSizeChanged(int n) {
    Q_UNUSED(n)
}

void MainWindow::onLoadFromFile() {
    const QString path = QFileDialog::getOpenFileName(this, "Загрузить матрицу", QString(), "Text (*.txt);;All (*)");
    if (path.isEmpty()) return;

    QString err;
    if (!matrixInputWidget->loadFromFile(path, err)) {
        QMessageBox::warning(this, "Ошибка загрузки", err);
    } else {
        appendLog("Загружено из файла: " + path);
    }
}

void MainWindow::onSaveToFile() {
    const QString path = QFileDialog::getSaveFileName(this, "Сохранить матрицу", QString(), "Text (*.txt);;All (*)");
    if (path.isEmpty()) return;

    QString err;
    if (!matrixInputWidget->saveToFile(path, err)) {
        QMessageBox::warning(this, "Ошибка сохранения", err);
    } else {
        appendLog("Сохранено в файл: " + path);
    }
}

void MainWindow::onRandomize() {
    matrixInputWidget->randomizeDiagonallyDominant();
    appendLog("Сгенерирована случайная диагонально доминирующая матрица");
}