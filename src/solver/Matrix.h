#pragma once

#include <vector>
#include <string>
#include <stdexcept>
#include <cmath>

namespace solver {

class Matrix {
public:
    Matrix() = default;
    explicit Matrix(size_t n) : n_(n), a_(n * n, 0.0) {}

    size_t size() const { return n_; }

    double& operator()(size_t i, size_t j) {
        if (i >= n_ || j >= n_) throw std::out_of_range("Matrix index out of range");
        return a_[i * n_ + j];
    }
    const double& operator()(size_t i, size_t j) const {
        if (i >= n_ || j >= n_) throw std::out_of_range("Matrix index out of range");
        return a_[i * n_ + j];
    }

    void swapRows(size_t i, size_t j) {
        if (i == j) return;
        for (size_t k = 0; k < n_; ++k) std::swap((*this)(i, k), (*this)(j, k));
    }

    std::vector<double> multiply(const std::vector<double>& x) const {
        if (x.size() != n_) throw std::invalid_argument("Dimension mismatch");
        std::vector<double> y(n_, 0.0);
        for (size_t i = 0; i < n_; ++i) {
            double s = 0.0;
            const size_t row = i * n_;
            for (size_t j = 0; j < n_; ++j) s += a_[row + j] * x[j];
            y[i] = s;
        }
        return y;
    }

    double residualInfNorm(const std::vector<double>& x, const std::vector<double>& b) const {
        const auto y = multiply(x);
        double norm = 0.0;
        for (size_t i = 0; i < n_; ++i) norm = std::max(norm, std::abs(y[i] - b[i]));
        return norm;
    }

    static Matrix identity(size_t n) {
        Matrix I(n);
        for (size_t i = 0; i < n; ++i) I(i, i) = 1.0;
        return I;
    }

private:
    size_t n_ {0};
    std::vector<double> a_;
};

} // namespace solver