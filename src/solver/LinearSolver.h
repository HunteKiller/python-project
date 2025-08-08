#pragma once

#include <string>
#include <vector>

namespace solver {

class Matrix;

class LinearSolver {
public:
    virtual ~LinearSolver() = default;

    // Returns true on success; x is filled with solution.
    // error contains message on failure.
    // iterations >= 0 for iterative methods; -1 for direct.
    // converged meaningful only for iterative methods.
    virtual bool solve(const Matrix& A,
                       const std::vector<double>& b,
                       std::vector<double>& x,
                       std::string& error,
                       int& iterations,
                       bool& converged) = 0;
};

} // namespace solver