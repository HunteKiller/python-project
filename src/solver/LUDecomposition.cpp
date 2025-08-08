#include "LUDecomposition.h"
#include "Matrix.h"

#include <cmath>
#include <limits>

namespace solver {

static constexpr double kEpsPivot = 1e-15;

static bool lupDecompose(const Matrix& A, std::vector<double>& L, std::vector<double>& U, std::vector<size_t>& P, std::string& error) {
    const size_t n = A.size();
    L.assign(n * n, 0.0);
    U.assign(n * n, 0.0);
    P.resize(n);
    for (size_t i = 0; i < n; ++i) P[i] = i;

    // Make a working copy of A
    std::vector<double> M(n * n, 0.0);
    for (size_t i = 0; i < n; ++i) for (size_t j = 0; j < n; ++j) M[i * n + j] = const_cast<Matrix&>(A)(i, j);

    for (size_t k = 0; k < n; ++k) {
        // Pivot
        size_t pivot = k;
        double maxAbs = std::abs(M[k * n + k]);
        for (size_t i = k + 1; i < n; ++i) {
            const double v = std::abs(M[i * n + k]);
            if (v > maxAbs) { maxAbs = v; pivot = i; }
        }
        if (maxAbs < kEpsPivot) { error = "Матрица вырожденная или почти вырожденная"; return false; }
        if (pivot != k) {
            for (size_t j = 0; j < n; ++j) std::swap(M[k * n + j], M[pivot * n + j]);
            std::swap(P[k], P[pivot]);
        }
        // Decompose
        for (size_t i = k + 1; i < n; ++i) {
            M[i * n + k] /= M[k * n + k];
            for (size_t j = k + 1; j < n; ++j) M[i * n + j] -= M[i * n + k] * M[k * n + j];
        }
    }

    // Extract L and U from M
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = 0; j < n; ++j) {
            if (i > j) { L[i * n + j] = M[i * n + j]; U[i * n + j] = 0.0; }
            else if (i == j) { L[i * n + j] = 1.0; U[i * n + j] = M[i * n + j]; }
            else { L[i * n + j] = 0.0; U[i * n + j] = M[i * n + j]; }
        }
    }

    return true;
}

static void permuteVector(const std::vector<size_t>& P, const std::vector<double>& b, std::vector<double>& pb) {
    const size_t n = b.size();
    pb.assign(n, 0.0);
    for (size_t i = 0; i < n; ++i) pb[i] = b[P[i]];
}

static void forwardSubstitution(const std::vector<double>& L, const std::vector<double>& pb, std::vector<double>& y) {
    const size_t n = y.size();
    for (size_t i = 0; i < n; ++i) {
        double s = pb[i];
        for (size_t j = 0; j < i; ++j) s -= L[i * n + j] * y[j];
        y[i] = s; // L has unit diagonal
    }
}

static bool backwardSubstitution(const std::vector<double>& U, const std::vector<double>& y, std::vector<double>& x) {
    const size_t n = x.size();
    for (int i = static_cast<int>(n) - 1; i >= 0; --i) {
        double s = y[static_cast<size_t>(i)];
        for (size_t j = static_cast<size_t>(i) + 1; j < n; ++j) s -= U[static_cast<size_t>(i) * n + j] * x[j];
        const double diag = U[static_cast<size_t>(i) * n + static_cast<size_t>(i)];
        if (std::abs(diag) < kEpsPivot) return false;
        x[static_cast<size_t>(i)] = s / diag;
    }
    return true;
}

bool LUSolver::solve(const Matrix& A,
                     const std::vector<double>& b,
                     std::vector<double>& x,
                     std::string& error,
                     int& iterations,
                     bool& converged) {
    iterations = -1;
    converged = true;

    const size_t n = A.size();
    if (b.size() != n) { error = "Размерности A и b не совпадают"; return false; }

    std::vector<double> L, U; std::vector<size_t> P;
    if (!lupDecompose(A, L, U, P, error)) return false;

    std::vector<double> pb; permuteVector(P, b, pb);
    std::vector<double> y(n, 0.0);
    forwardSubstitution(L, pb, y);

    x.assign(n, 0.0);
    if (!backwardSubstitution(U, y, x)) { error = "Особенность на верхней треугольной матрице"; return false; }

    return true;
}

} // namespace solver