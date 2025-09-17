#ifndef __SUDOKU_NAKED_SINGLE_SOLVER_CPP__
#define __SUDOKU_NAKED_SINGLE_SOLVER_CPP__

namespace Sudoku {

class Board;
class Result;

class NakedSingleSolver {

public:
    NakedSingleSolver() = default;
    ~NakedSingleSolver() = default;

    Result step(Board &board) const;
};

} // namespace Sudoku

#endif