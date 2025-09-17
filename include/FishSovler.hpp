#ifndef __SUDOKU_FISH_SOLVER_CPP__
#define __SUDOKU_FISH_SOLVER_CPP__

#include <string>

namespace Sudoku {

class Board;
class Result;

class FishSolver {

public:
    FishSolver() = default;
    ~FishSolver() = default;

    Result step(Board &board, int tupleSize, int type) const;

private:
    string getTechniqueName(int tupleSize) const;
};

} // namespace Sudoku

#endif