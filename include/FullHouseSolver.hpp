#ifndef __SUDOKU_FULL_HOUSE_SOLVER_CPP__
#define __SUDOKU_FULL_HOUSE_SOLVER_CPP__

namespace Sudoku {

class Board;
class Result;

class FullHouseSolver {

public:
    FullHouseSolver() = default;
    ~FullHouseSolver() = default;

    Result step(Board &board, int type) const;
};

} // namespace Sudoku

#endif