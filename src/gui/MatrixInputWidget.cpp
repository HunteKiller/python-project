#include "MatrixInputWidget.h"

#include <QGridLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QLabel>
#include <QRandomGenerator>
#include <QSpinBox>
#include <QTableWidget>
#include <QTableWidgetItem>

#include <fstream>
#include <sstream>

#include "../solver/Matrix.h"

MatrixInputWidget::MatrixInputWidget(QWidget* parent) : QWidget(parent) {
    buildUi();
}

void MatrixInputWidget::buildUi() {
    auto* layout = new QGridLayout(this);

    sizeSpin = new QSpinBox(this);
    sizeSpin->setRange(1, 200);
    sizeSpin->setValue(3);

    layout->addWidget(new QLabel("Размер N:"), 0, 0);
    layout->addWidget(sizeSpin, 0, 1);

    auto* groupA = new QGroupBox("Матрица A", this);
    auto* groupB = new QGroupBox("Вектор b", this);

    tableA = new QTableWidget(this);
    tableB = new QTableWidget(this);

    tableA->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableA->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);

    tableB->setColumnCount(1);
    tableB->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableB->setHorizontalHeaderLabels({"b"});

    auto* layA = new QGridLayout(groupA);
    layA->addWidget(tableA, 0, 0);
    groupA->setLayout(layA);

    auto* layB = new QGridLayout(groupB);
    layB->addWidget(tableB, 0, 0);
    groupB->setLayout(layB);

    layout->addWidget(groupA, 1, 0, 1, 2);
    layout->addWidget(groupB, 2, 0, 1, 2);

    resizeTables(sizeSpin->value());

    connect(sizeSpin, qOverload<int>(&QSpinBox::valueChanged), this, &MatrixInputWidget::onSizeChanged);
}

void MatrixInputWidget::resizeTables(int n) {
    tableA->setRowCount(n);
    tableA->setColumnCount(n);

    QStringList headers;
    for (int j = 0; j < n; ++j) headers << QString::number(j);
    tableA->setHorizontalHeaderLabels(headers);
    tableA->setVerticalHeaderLabels(headers);

    tableB->setRowCount(n);
}

void MatrixInputWidget::onSizeChanged(int n) {
    resizeTables(n);
}

bool MatrixInputWidget::readMatrixAndVector(solver::Matrix& A, std::vector<double>& b, QString& error) const {
    const int n = tableA->rowCount();
    if (n <= 0) {
        error = "Размер должен быть > 0";
        return false;
    }

    A = solver::Matrix(static_cast<size_t>(n));
    b.assign(static_cast<size_t>(n), 0.0);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            auto* item = tableA->item(i, j);
            bool ok = false;
            const double val = item ? item->text().toDouble(&ok) : 0.0;
            if (!ok) {
                error = QString("Некорректное значение в A[%1,%2]").arg(i).arg(j);
                return false;
            }
            A(static_cast<size_t>(i), static_cast<size_t>(j)) = val;
        }
        auto* itemB = tableB->item(i, 0);
        bool okb = false;
        const double valB = itemB ? itemB->text().toDouble(&okb) : 0.0;
        if (!okb) {
            error = QString("Некорректное значение в b[%1]").arg(i);
            return false;
        }
        b[static_cast<size_t>(i)] = valB;
    }

    return true;
}

bool MatrixInputWidget::loadFromFile(const QString& path, QString& error) {
    std::ifstream in(path.toStdString());
    if (!in.is_open()) {
        error = "Не удалось открыть файл";
        return false;
    }

    int n = 0;
    in >> n;
    if (!in.good() || n <= 0) {
        error = "Некорректный размер";
        return false;
    }

    resizeTables(n);
    sizeSpin->setValue(n);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            double v = 0.0;
            in >> v;
            if (!in.good()) { error = "Недостаточно данных для матрицы A"; return false; }
            auto* it = new QTableWidgetItem(QString::number(v, 'g', 12));
            tableA->setItem(i, j, it);
        }
    }

    for (int i = 0; i < n; ++i) {
        double v = 0.0;
        in >> v;
        if (!in.good()) { error = "Недостаточно данных для вектора b"; return false; }
        auto* it = new QTableWidgetItem(QString::number(v, 'g', 12));
        tableB->setItem(i, 0, it);
    }

    return true;
}

bool MatrixInputWidget::saveToFile(const QString& path, QString& error) const {
    solver::Matrix A;
    std::vector<double> b;
    if (!readMatrixAndVector(A, b, error)) return false;

    std::ofstream out(path.toStdString());
    if (!out.is_open()) {
        error = "Не удалось открыть файл для записи";
        return false;
    }

    const int n = static_cast<int>(A.size());
    out << n << "\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            out << A(static_cast<size_t>(i), static_cast<size_t>(j));
            if (j + 1 < n) out << ' ';
        }
        out << "\n";
    }
    for (int i = 0; i < n; ++i) {
        out << b[static_cast<size_t>(i)];
        if (i + 1 < n) out << ' ';
    }
    out << "\n";

    return true;
}

void MatrixInputWidget::randomizeDiagonallyDominant() {
    const int n = sizeSpin->value();
    resizeTables(n);

    auto* rng = QRandomGenerator::global();
    auto randRange = [&](double a, double b) -> double {
        return a + (b - a) * rng->generateDouble();
    };

    for (int i = 0; i < n; ++i) {
        double rowSum = 0.0;
        for (int j = 0; j < n; ++j) {
            if (i == j) continue;
            const double v = randRange(-5.0, 5.0);
            rowSum += std::abs(v);
            tableA->setItem(i, j, new QTableWidgetItem(QString::number(v, 'g', 12)));
        }
        const double diag = rowSum + randRange(1.0, 5.0);
        tableA->setItem(i, i, new QTableWidgetItem(QString::number(diag, 'g', 12)));
        const double bi = randRange(-5.0, 5.0);
        tableB->setItem(i, 0, new QTableWidgetItem(QString::number(bi, 'g', 12)));
    }
}