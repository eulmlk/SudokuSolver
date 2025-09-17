#include <Board.hpp>
#include <Combination.hpp>
#include <FishSovler.hpp>
#include <Result.hpp>

#include <cassert>
#include <map>
#include <set>

#include <fstream>
using std::ofstream, std::endl;

using std::set, std::map, std::move, std::to_string;

namespace Sudoku {

// step function - Perform a single step of the Fish technique
// And return true if a number is removed from a cell successfully
// Type 1 - Row, 2 - Column
Result FishSolver::step(Board &board, int tupleSize, int type) const {
    assert(tupleSize > 1);
    assert(type == 1 || type == 2);

    int n = board.board.size();     // Size of the board
    int from = type, to = 3 - type; // The 'from' and 'to' regions

    Combination comb;
    const vector<vector<int>> tuples = comb.comb(n, tupleSize);
    vector<vector<int>> occurences(n, vector<int>(n, 0)); // Number of occurences of a number in a region

    // Loop through every region
    for (int i = 0; i < n; ++i) {
        // Loop through every cell in the region
        for (int j = 0; j < n; ++j) {
            auto [r, c] = board.getInds(i, j, from); // Coordinates of the cell

            // If the cell is not empty, skip to the next cell
            if (board.board[r][c] != 0)
                continue;

            // Loop through every number
            for (int num = 0; num < n; ++num) {
                // If the number is a pencil mark in the cell, increment the occurence count
                if (board.pencils[r][c][num]) {
                    int mask = 1 << j;          // Mask of the cell index
                    occurences[num][i] |= mask; // Set the bit at the cell index
                }
            }
        }
    }

    // Loop through every number
    for (int num = 0; num < n; ++num) {
        // Loop through ever possible combination of 'tupleSize' regions
        for (auto &regs : tuples) {
            vector<bool> curRegs(n, false);

            for (int reg : regs)
                curRegs[reg] = true;

            int mask = 0; // Mask of the regions this number belongs to
            bool valid = true;

            for (int reg : regs) {
                if (occurences[num][reg] == 0) {
                    valid = false;
                    break;
                }

                mask |= occurences[num][reg];
            }

            if (!valid)
                continue;

            if (comb.popCount(mask) != tupleSize)
                continue;

            Result::Step step1;
            int val = 0;
            for (int reg : regs)
                step1.specialRegions[{reg, from}] = (val++) % 2 ? 1 : -1;

            Result::Step step2 = step1;

            for (int i = 0; i < n; ++i) {
                if ((mask & (1 << i)) == 0)
                    continue;

                for (int j = 0; j < n; ++j) {
                    auto [r, c] = board.getInds(i, j, to);

                    if (curRegs[j]) {
                        if (board.pencils[r][c][num]) {
                            step1.specialPencils[{r, c, num}] = 7;
                            step2.specialPencils[{r, c, num}] = 7;
                        }

                        continue;
                    }

                    if (board.pencils[r][c][num]) {
                        step1.specialPencils[{r, c, num}] = 9;
                        step2.removedPencils.emplace_back(r, c, num);
                    }
                }
            }

            if (step2.removedPencils.size()) {
                Result result(board, getTechniqueName(tupleSize));
                result.addStep(move(step1));
                result.addStep(move(step2));
                return result;
            }
        }
    }

    // long long iters = 0;
    // for (int num = 0; num < n; ++num) {
    //     ++iters;

    //     for (auto &outer : tuples) {
    //         ++iters;

    //         set<int> cells(outer.begin(), outer.end());

    //         for (auto &inner : tuples) {
    //             ++iters;

    //             set<int> nums;
    //             bool otherCells = false;

    //             for (int i : inner) {
    //                 ++iters;
    //                 bool found = false;

    //                 for (int j = 0; j < n; ++j) {
    //                     ++iters;
    //                     auto [r, c] = board.getInds(i, j, type);

    //                     if (cells.count(j)) {
    //                         if (board.board[r][c] != 0) {
    //                             found = false;
    //                             break;
    //                         }

    //                         if (board.pencils[r][c][num]) {
    //                             nums.insert(j);
    //                             found = true;
    //                         }
    //                     } else {
    //                         if (board.pencils[r][c][num]) {
    //                             otherCells = true;
    //                             break;
    //                         }
    //                     }
    //                 }

    //                 if (!found)
    //                     otherCells = true;

    //                 if (otherCells)
    //                     break;
    //             }

    //             if (otherCells || nums.size() < cells.size())
    //                 continue;

    //             bool removed = false;
    //             set<int> cells2(inner.begin(), inner.end());

    //             for (int i = 0; i < n; ++i) {
    //                 ++iters;

    //                 if (cells2.count(i))
    //                     continue;

    //                 for (int j : outer) {
    //                     ++iters;

    //                     auto [r, c] = board.getInds(i, j, type);

    //                     if (board.pencils[r][c][num]) {
    //                         removed = true;
    //                         board.pencils[r][c][num] = false;
    //                     }
    //                 }
    //             }

    //             if (removed)
    //                 return true;
    //         }
    //     }
    // }

    // ofstream file("HT", std::ios::app);
    // file << n << ' ' << tupleSize << " " << iters << endl;

    return Result();
}

string FishSolver::getTechniqueName(int tupleSize) const {
    switch (tupleSize) {
    case 2:
        return "X_Wing";

    case 3:
        return "Swordfish";

    case 4:
        return "Jellyfish";

    default:
        return "Fish_" + to_string(tupleSize) + "_Tuple";
    }
}

} // namespace Sudoku
