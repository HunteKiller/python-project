#pragma once

#include <QWidget>
#include <vector>

class QSpinBox;
class QTableWidget;

namespace solver { class Matrix; }

class MatrixInputWidget : public QWidget {
    Q_OBJECT
public:
    explicit MatrixInputWidget(QWidget* parent = nullptr);

    bool readMatrixAndVector(solver::Matrix& A, std::vector<double>& b, QString& error) const;
    bool loadFromFile(const QString& path, QString& error);
    bool saveToFile(const QString& path, QString& error) const;

    void randomizeDiagonallyDominant();

private slots:
    void onSizeChanged(int n);

private:
    void buildUi();
    void resizeTables(int n);

private:
    QSpinBox* sizeSpin {nullptr};
    QTableWidget* tableA {nullptr};
    QTableWidget* tableB {nullptr};
};