#include <Board.hpp>
#include <ExactCoverSovler.hpp>
#include <Shuffler.hpp>

#include <algorithm>

namespace Sudoku {

ExactCoverSolver::ExactCoverSolver(Board &board)
    : board(board), n(board.board.size()), rows(n + 1), cols(4 * n * n),
      counts(rows), nodes(rows, vector<Node>(cols)) {}

bool ExactCoverSolver::solve(bool reverse, bool random) {
    populate(reverse, random);

    if (algXSearch()) {
        while (stk.size()) {
            Node *node = stk.top();
            stk.pop();

            int row = node->row;
            int ind = row / n, num = row % n + 1;
            int r = ind / n, c = ind % n;

            board.setCellp(r, c, num);
        }

        return true;
    }

    return false;
}

ExactCoverSolver::Node *ExactCoverSolver::insert(int row, int col) {
    int ptr = nodes[0][col].count + 1;

    Node *node = &nodes[ptr][col];

    node->row = row;
    node->col = col;
    node->up = &nodes[ptr - 1][col];
    node->up->down = node;

    ++nodes[0][col].count;
    return node;
}

ExactCoverSolver::Node *ExactCoverSolver::getMinCol() {
    for (int i = 0; i < rows; ++i) {
        if (counts[i].right != &counts[i])
            return counts[i].right;
    }

    return nullptr;
}

void ExactCoverSolver::cover(Node *node) {
    Node *head = &nodes[0][node->col];

    head->right->left = head->left;
    head->left->right = head->right;

    for (Node *curV = head->down; curV != head; curV = curV->down) {
        for (Node *curH = curV->right; curH != curV; curH = curH->right) {
            curH->up->down = curH->down;
            curH->down->up = curH->up;

            Node *curHead = &nodes[0][curH->col];
            --curHead->count;

            if (curHead->right->left == curHead) {
                curHead->right->left = curHead->left;
                curHead->left->right = curHead->right;

                curHead->right = counts[curHead->count].right;
                curHead->left = &counts[curHead->count];

                counts[curHead->count].right->left = curHead;
                counts[curHead->count].right = curHead;
            }
        }
    }
}

void ExactCoverSolver::uncover(Node *node) {
    Node *head = &nodes[0][node->col];

    head->right = counts[head->count].right;
    head->left = &counts[head->count];

    counts[head->count].right->left = head;
    counts[head->count].right = head;

    for (Node *curV = head->down; curV != head; curV = curV->down) {
        for (Node *curH = curV->right; curH != curV; curH = curH->right) {
            curH->up->down = curH;
            curH->down->up = curH;

            Node *curHead = &nodes[0][curH->col];
            ++curHead->count;

            if (curHead->right->left == curHead) {
                curHead->right->left = curHead->left;
                curHead->left->right = curHead->right;

                curHead->right = counts[curHead->count].right;
                curHead->left = &counts[curHead->count];

                counts[curHead->count].right->left = curHead;
                counts[curHead->count].right = curHead;
            }
        }
    }
}

void ExactCoverSolver::initCover(Node *node) {
    node->count = n + 1;

    for (Node *curV = node->down; curV != node; curV = curV->down) {
        for (Node *curH = curV->right; curH != curV; curH = curH->right) {
            curH->up->down = curH->down;
            curH->down->up = curH->up;

            --nodes[0][curH->col].count;
        }
    }
}

void ExactCoverSolver::populate(bool reverse, bool random) {
    while (stk.size())
        stk.pop();

    for (int i = 0; i < cols; ++i)
        nodes[0][i].count = 0;

    for (int i = 0; i < rows; ++i) {
        counts[i].left = &counts[i];
        counts[i].right = &counts[i];
    }

    vector<Node *> toCover;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (board.board[i][j] != 0) {
                int row = j + n * i;
                row = row * n + board.board[i][j] - 1;

                toCover.push_back(&nodes[0][onePerCell(row)]);
                toCover.push_back(&nodes[0][onePerRow(row)]);
                toCover.push_back(&nodes[0][onePerCol(row)]);
                toCover.push_back(&nodes[0][onePerBox(row)]);

                int count = nodes[0][onePerCell(row)].count + 1;
                Node *node = &nodes[count][onePerCell(row)];
                node->row = row;

                stk.push(node);
            } else {
                vector<int> nums;
                for (int i = 0; i < n; ++i)
                    nums.push_back(i);

                if (random)
                    Shuffler::shuffle(nums);

                if (reverse)
                    std::reverse(nums.begin(), nums.end());

                for (int num : nums) {
                    int row = j + n * i;
                    row = row * n + num;

                    Node *node1 = insert(row, onePerCell(row));
                    Node *node2 = insert(row, onePerRow(row));
                    Node *node3 = insert(row, onePerCol(row));
                    Node *node4 = insert(row, onePerBox(row));

                    node1->right = node2;
                    node2->right = node3;
                    node3->right = node4;
                    node4->right = node1;

                    node1->left = node4;
                    node2->left = node1;
                    node3->left = node2;
                    node4->left = node3;
                }
            }
        }
    }

    for (int i = 0; i < cols; ++i) {
        Node *node = &nodes[0][i];
        node->up = &nodes[node->count][i];
        nodes[node->count][i].down = node;
    }

    for (Node *node : toCover)
        initCover(node);

    for (int i = 0; i < cols; ++i) {
        Node *node = &nodes[0][i];
        if (node->count > n)
            continue;

        node->left = &counts[node->count];
        node->right = counts[node->count].right;
        counts[node->count].right->left = node;
        counts[node->count].right = node;
    }
}

bool ExactCoverSolver::algXSearch() {
    Node *curCol = getMinCol();
    if (!curCol)
        return true;

    if (curCol->count == 0)
        return false;

    int beginSize = stk.size();
    Node *curV = curCol->down;

    while (true) {
        stk.push(curV);
        Node *curH = curV;

        do {
            cover(curH);
            curH = curH->right;
        } while (curH != curV);

        curCol = getMinCol();
        if (!curCol)
            return true;

        if (curCol->count != 0) {
            curV = curCol->down;
            continue;
        }

        do {
            if (stk.size() == beginSize)
                return false;

            curV = stk.top();
            stk.pop();
            curH = curV->left;

            do {
                uncover(curH);
                curH = curH->left;
            } while (curH != curV->left);

            curV = curV->down;
        } while (curV == &nodes[0][curV->up->col]);
    }
}

int ExactCoverSolver::onePerCell(int row) { return row / n; }

int ExactCoverSolver::onePerRow(int row) {
    return (row % n) + (row / (n * n) * n) + n * n;
}

int ExactCoverSolver::onePerCol(int row) { return row % (n * n) + 2 * n * n; }

int ExactCoverSolver::onePerBox(int row) {
    int di = board.di, dj = board.dj;
    int temp = row / (n * dj);
    int magic = n * ((temp % di) + (temp / (di * di) * di));
    return row % n + magic + 3 * n * n;
}

} // namespace Sudoku