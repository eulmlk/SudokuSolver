#ifndef __SUDOKU_CHEAT_SOLVER_HPP__
#define __SUDOKU_CHEAT_SOLVER_HPP__

namespace Sudoku {

class Board;
class Result;

class CheatSolver {

public:
    CheatSolver() = default;
    ~CheatSolver() = default;

    Result step(Board &board) const;
};

} // namespace Sudoku

#endif