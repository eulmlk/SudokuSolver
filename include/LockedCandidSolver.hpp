#ifndef __SUDOKU_LOCKED_CANDIDATE_SOLVER_CPP__
#define __SUDOKU_LOCKED_CANDIDATE_SOLVER_CPP__

namespace Sudoku {

class Board;
class Result;

class LockedCandidSolver {

public:
    LockedCandidSolver() = default;
    ~LockedCandidSolver() = default;

    Result step(Board &board, int from, int to) const;
};

} // namespace Sudoku

#endif
