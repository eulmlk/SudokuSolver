#ifndef __SUODKU_COLOR_SOLVER_HPP__
#define __SUODKU_COLOR_SOLVER_HPP__

namespace Sudoku {

class Board;
class Result;

class ColorSolver {

public:
    ColorSolver() = default;
    ~ColorSolver() = default;

    Result step(Board &board) const;
};

} // namespace Sudoku

#endif