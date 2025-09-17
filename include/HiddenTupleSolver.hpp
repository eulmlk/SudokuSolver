#ifndef __SUDOKU_HIDDEN_TUPLE_SOLVER_CPP__
#define __SUDOKU_HIDDEN_TUPLE_SOLVER_CPP__

#include <string>

namespace Sudoku {

class Board;
class Result;

class HiddenTupleSolver {

public:
    HiddenTupleSolver() = default;
    ~HiddenTupleSolver() = default;

    Result step(Board &board, int tupleSize, int type) const;

private:
    string getTechniqueName(int tupleSize) const;
};

} // namespace Sudoku

#endif