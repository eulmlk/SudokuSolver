#include <Board.hpp>
#include <Combination.hpp>
#include <NakedTupleSolver.hpp>
#include <Result.hpp>

#include <map>
#include <set>

using std::set, std::move, std::to_string;

namespace Sudoku {

// step function - Perform a single step of the Naked Tuple technique
// And return true if a number is placed in a cell successfully
// Type 0 - Box, 1 - Row, 2 - Column
// Tuple size 1 - Naked Single, 2 - Naked Pair, 3 - Naked Triple, ...
Result NakedTupleSolver::step(Board &board, int tupleSize, int type) const {
    // If the tuple size is 1, call the stepSingle function
    if (tupleSize == 1)
        return stepSingle(board, type);

    Combination comb;           // Create a Combination object to generate combinations
    int n = board.board.size(); // Size of the board

    // Generate all combinations of 'tupleSize' elements from 'n'
    const vector<vector<int>> &tuples = comb.comb(n, tupleSize);
    vector<vector<int>> occurences(n, vector<int>(n, 0)); // Number of occurences of a number in a region

    // Loop through every region
    for (int i = 0; i < n; ++i) {
        // Loop through every cell in the region
        for (int j = 0; j < n; ++j) {
            auto [r, c] = board.getInds(i, j, type); // Coordinates of the cell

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

    // Loop through every possible combination of 'tupleSize' numbers
    for (auto &nums : tuples) {
        vector<bool> curNums(n, false); // Set of the numbers in the combination
        for (int num : nums)
            curNums[num] = true;

        vector<int> otherNums; // Vector of the other numbers

        // Loop through every number
        for (int num = 0; num < n; ++num) {
            // If the number is not part of the combination, add it to the vector
            if (!curNums[num])
                otherNums.push_back(num);
        }

        // Loop through every region
        for (int i = 0; i < n; ++i) {
            int mask = 0;      // Mask to check if the combination is present in the region
            int otherMask = 0; // Mask to check if the other numbers are present in the region

            // Loop through every number in the combination
            bool valid = true;
            for (int num : nums) {
                // If the number has no occurences in the region, skip to the next region
                if (occurences[num][i] == 0) {
                    valid = false;
                    break;
                }

                mask |= occurences[num][i]; // Union of the occurence masks
            }

            if (!valid)
                continue;

            // Loop through every number not in the combination
            for (int num : otherNums)
                otherMask |= occurences[num][i]; // Union of the occurence masks

            int specialMask = mask & ~otherMask; // Mask of the combination

            // If the number of set bits in the mask of other numbers is not equal to
            // 'n - tupleSize', then skip to the next region
            if (comb.popCount(specialMask) != tupleSize)
                continue;

            // If the number of set bits in the other mask
            // is not zero, then skip to the next region
            if (specialMask == mask)
                continue;

            Result::Step step1;
            step1.specialRegions[{i, type}] = 1;
            Result::Step step2 = step1;

            // Loop through every cell in the region
            for (int j = 0; j < n; ++j) {
                auto [r, c] = board.getInds(i, j, type); // Coordinates of the cell

                // If the cell contains a number, skip to the next cell
                if (board.board[r][c] != 0)
                    continue;

                // If the cell is part of the combination, skip to the next cell
                if (specialMask & (1 << j)) {
                    step1.specialCells[{r, c}] = 4;
                    step2.specialCells[{r, c}] = 4;

                    // Loop through every number in the combination
                    for (int num : nums) {
                        // If the number is a pencil mark in the cell, place the number in the cell
                        if (board.pencils[r][c][num]) {
                            step1.specialPencils[{r, c, num}] = 7;
                            step2.specialPencils[{r, c, num}] = 7;
                        }
                    }

                    continue;
                }

                // Loop through every number
                for (int num : nums) {
                    // Remove the pencil mark of the number in the cell
                    step1.specialPencils[{r, c, num}] = 9;
                    step2.removedPencils.emplace_back(r, c, num);
                }
            }

            // If there is a removed pencil mark, return the result
            Result result(board, getTechniqueName(tupleSize));
            result.addStep(move(step1));
            result.addStep(move(step2));
            return result;
        }
    }

    return Result();
}

// stepSingle function - Perform a single step of the Naked Single technique
// And return true if a number is placed in a cell successfully
// Type 0 - Box, 1 - Row, 2 - Column
Result NakedTupleSolver::stepSingle(Board &board, int type) const {
    int n = board.board.size(); // Size of the board

    // Loop through every region
    for (int i = 0; i < n; ++i) {
        // Loop through every cell in the region
        for (int j = 0; j < n; ++j) {
            auto [r, c] = board.getInds(i, j, type); // Coordinates of the cell

            // If the cell is not empty, skip to the next cell
            if (board.board[r][c] != 0)
                continue;

            int onlyNum = -1; // The only number in the cell
            int count = 0;    // Number of pencil marks in the cell

            // Loop through every number
            for (int num = 0; num < n; ++num) {
                // If the number is a pencil mark in the cell, place the number in the cell
                if (board.pencils[r][c][num]) {
                    onlyNum = num;
                    ++count;
                }

                // If the number of pencil marks is greater than 1, skip to the next cell
                if (count > 1)
                    break;
            }

            // If the number of pencil marks is not 1, skip to the next cell
            if (count != 1)
                continue;

            Result::Step step1;
            step1.specialCells[{r, c}] = 4;

            Result::Step step2 = step1;
            step1.specialPencils[{r, c, onlyNum}] = 7;
            step2.addedNumbers.emplace_back(r, c, onlyNum);

            Result result(board, getTechniqueName(1));
            result.addStep(move(step1));
            result.addStep(move(step2));
            return result;
        }
    }

    return Result();
}

// getTechniqueName function - Return the name of the technique based on the tuple size
string NakedTupleSolver::getTechniqueName(int tupleSize) const {
    switch (tupleSize) {
    case 1:
        return "Naked_Single";

    case 2:
        return "Naked_Pairs";

    case 3:
        return "Naked_Triples";

    case 4:
        return "Naked_Quads";

    default:
        return "Naked_" + to_string(tupleSize) + "_Tuples";
    }
}

} // namespace Sudoku