#include "GaussianElimination.h"
#include "Matrix.h"

#include <cmath>
#include <limits>

namespace solver {

static constexpr double kEpsPivot = 1e-15;

bool GaussianEliminationSolver::solve(const Matrix& A,
                                      const std::vector<double>& b,
                                      std::vector<double>& x,
                                      std::string& error,
                                      int& iterations,
                                      bool& converged) {
    iterations = -1;
    converged = true;

    const size_t n = A.size();
    if (b.size() != n) { error = "Размерности A и b не совпадают"; return false; }

    // Create augmented matrix [A|b]
    std::vector<double> aug(n * (n + 1), 0.0);
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = 0; j < n; ++j) aug[i * (n + 1) + j] = const_cast<Matrix&>(A)(i, j);
        aug[i * (n + 1) + n] = b[i];
    }

    // Forward elimination with partial pivoting
    for (size_t k = 0; k < n; ++k) {
        // Find pivot
        size_t pivot = k;
        double maxAbs = std::abs(aug[k * (n + 1) + k]);
        for (size_t i = k + 1; i < n; ++i) {
            double v = std::abs(aug[i * (n + 1) + k]);
            if (v > maxAbs) { maxAbs = v; pivot = i; }
        }
        if (maxAbs < kEpsPivot) { error = "Матрица вырожденная или почти вырожденная"; return false; }

        // Swap rows if needed
        if (pivot != k) {
            for (size_t j = k; j <= n; ++j) std::swap(aug[k * (n + 1) + j], aug[pivot * (n + 1) + j]);
        }

        // Eliminate below
        const double akk = aug[k * (n + 1) + k];
        for (size_t i = k + 1; i < n; ++i) {
            const double factor = aug[i * (n + 1) + k] / akk;
            aug[i * (n + 1) + k] = 0.0;
            for (size_t j = k + 1; j <= n; ++j) aug[i * (n + 1) + j] -= factor * aug[k * (n + 1) + j];
        }
    }

    // Back substitution
    x.assign(n, 0.0);
    for (int i = static_cast<int>(n) - 1; i >= 0; --i) {
        double s = aug[i * (n + 1) + n];
        for (size_t j = i + 1; j < n; ++j) s -= aug[i * (n + 1) + j] * x[j];
        const double diag = aug[i * (n + 1) + i];
        if (std::abs(diag) < kEpsPivot) { error = "Нулевой диагональный элемент при обратном ходе"; return false; }
        x[i] = s / diag;
    }

    return true;
}

} // namespace solver