#ifndef __SUDOKU_CROSS_HATCH_SOLVER_CPP__
#define __SUDOKU_CROSS_HATCH_SOLVER_CPP__

namespace Sudoku {

class Board;
class Result;

class CrossHatchSolver {

public:
    CrossHatchSolver() = default;
    ~CrossHatchSolver() = default;

    Result step(Board &board, int type) const;
};

} // namespace Sudoku

#endif