#ifndef __SUDOKU_NAKED_TUPLE_SOLVER_CPP__
#define __SUDOKU_NAKED_TUPLE_SOLVER_CPP__

#include <string>

namespace Sudoku {

class Board;
class Result;

class NakedTupleSolver {

public:
    NakedTupleSolver() = default;
    ~NakedTupleSolver() = default;

    Result step(Board &board, int tupleSize, int type) const;

private:
    Result stepSingle(Board &board, int type) const;
    string getTechniqueName(int tupleSize) const;
};

} // namespace Sudoku

#endif