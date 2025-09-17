#ifndef __SUDOKU_EXACT_COVER_SOLVER_HPP__
#define __SUDOKU_EXACT_COVER_SOLVER_HPP__

#include <stack>
#include <vector>

using std::vector, std::stack;

namespace Sudoku {

class Board;

class ExactCoverSolver {

    struct Node {
        int row, col, count;
        Node *up, *down, *left, *right;
    };

public:
    ExactCoverSolver(Board &board);
    ~ExactCoverSolver() = default;

    bool solve(bool reverse = false, bool random = false);

private:
    Node *insert(int row, int col);
    Node *getMinCol();
    void cover(Node *node);
    void uncover(Node *node);

    void initCover(Node *node);
    void populate(bool reverse, bool random);
    bool algXSearch();

    int onePerCell(int row);
    int onePerRow(int row);
    int onePerCol(int row);
    int onePerBox(int row);

private:
    Board &board;
    int n, rows, cols;
    vector<vector<Node>> nodes;
    vector<Node> counts;
    stack<Node *> stk;
};

} // namespace Sudoku

#endif