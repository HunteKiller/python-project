#pragma once

#include <QMainWindow>
#include <memory>

class QComboBox;
class QDoubleSpinBox;
class QSpinBox;
class QPushButton;
class QPlainTextEdit;
class QTableWidget;

namespace solver {
class Matrix;
}

class MatrixInputWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private slots:
    void onSolveClicked();
    void onSizeChanged(int n);
    void onLoadFromFile();
    void onSaveToFile();
    void onRandomize();

private:
    void buildUi();
    void connectSignals();
    void appendLog(const QString& text);
    void displaySolution(const std::vector<double>& x, double residualNorm, int iterations, bool converged);

private:
    MatrixInputWidget* matrixInputWidget {nullptr};

    // Controls panel
    QComboBox* methodCombo {nullptr};
    QDoubleSpinBox* tolSpin {nullptr};
    QSpinBox* maxIterSpin {nullptr};
    QPushButton* solveButton {nullptr};
    QPushButton* loadButton {nullptr};
    QPushButton* saveButton {nullptr};
    QPushButton* randomButton {nullptr};

    // Output
    QTableWidget* solutionTable {nullptr};
    QPlainTextEdit* logArea {nullptr};
};