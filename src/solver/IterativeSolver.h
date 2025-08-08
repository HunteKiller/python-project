#pragma once

#include "LinearSolver.h"

namespace solver {

class IterativeBase : public LinearSolver {
public:
    IterativeBase(double tol, int maxIter) : tol_(tol), maxIter_(maxIter) {}
    virtual ~IterativeBase() = default;
protected:
    double tol_ {1e-8};
    int maxIter_ {10000};
};

class JacobiSolver : public IterativeBase {
public:
    JacobiSolver(double tol, int maxIter) : IterativeBase(tol, maxIter) {}
    bool solve(const Matrix& A,
               const std::vector<double>& b,
               std::vector<double>& x,
               std::string& error,
               int& iterations,
               bool& converged) override;
};

class GaussSeidelSolver : public IterativeBase {
public:
    GaussSeidelSolver(double tol, int maxIter) : IterativeBase(tol, maxIter) {}
    bool solve(const Matrix& A,
               const std::vector<double>& b,
               std::vector<double>& x,
               std::string& error,
               int& iterations,
               bool& converged) override;
};

} // namespace solver