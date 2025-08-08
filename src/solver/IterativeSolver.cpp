#include "IterativeSolver.h"
#include "Matrix.h"

#include <cmath>
#include <limits>

namespace solver {

static constexpr double kEpsDiag = 1e-15;

static bool hasZeroDiagonal(const Matrix& A) {
    const size_t n = A.size();
    for (size_t i = 0; i < n; ++i) if (std::abs(const_cast<Matrix&>(A)(i, i)) < kEpsDiag) return true;
    return false;
}

bool JacobiSolver::solve(const Matrix& A,
                         const std::vector<double>& b,
                         std::vector<double>& x,
                         std::string& error,
                         int& iterations,
                         bool& converged) {
    const size_t n = A.size();
    if (b.size() != n) { error = "Размерности A и b не совпадают"; return false; }
    if (hasZeroDiagonal(A)) { error = "Нулевой элемент на диагонали"; return false; }

    x.assign(n, 0.0);
    std::vector<double> xNew(n, 0.0);

    iterations = 0;
    converged = false;

    while (iterations < maxIter_) {
        for (size_t i = 0; i < n; ++i) {
            double s = b[i];
            for (size_t j = 0; j < n; ++j) if (i != j) s -= const_cast<Matrix&>(A)(i, j) * x[j];
            xNew[i] = s / const_cast<Matrix&>(A)(i, i);
        }

        // Check convergence in infinity norm
        double diff = 0.0;
        for (size_t i = 0; i < n; ++i) diff = std::max(diff, std::abs(xNew[i] - x[i]));
        x.swap(xNew);
        ++iterations;
        if (diff < tol_) { converged = true; break; }
    }

    return true;
}

bool GaussSeidelSolver::solve(const Matrix& A,
                              const std::vector<double>& b,
                              std::vector<double>& x,
                              std::string& error,
                              int& iterations,
                              bool& converged) {
    const size_t n = A.size();
    if (b.size() != n) { error = "Размерности A и b не совпадают"; return false; }
    if (hasZeroDiagonal(A)) { error = "Нулевой элемент на диагонали"; return false; }

    x.assign(n, 0.0);
    iterations = 0;
    converged = false;

    while (iterations < maxIter_) {
        double diff = 0.0;
        for (size_t i = 0; i < n; ++i) {
            double s = b[i];
            for (size_t j = 0; j < n; ++j) if (i != j) s -= const_cast<Matrix&>(A)(i, j) * x[j];
            const double xiNew = s / const_cast<Matrix&>(A)(i, i);
            diff = std::max(diff, std::abs(xiNew - x[i]));
            x[i] = xiNew;
        }
        ++iterations;
        if (diff < tol_) { converged = true; break; }
    }

    return true;
}

} // namespace solver