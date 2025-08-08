#pragma once

#include "LinearSolver.h"
#include <vector>

namespace solver {

class LUSolver : public LinearSolver {
public:
    bool solve(const Matrix& A,
               const std::vector<double>& b,
               std::vector<double>& x,
               std::string& error,
               int& iterations,
               bool& converged) override;
};

} // namespace solver