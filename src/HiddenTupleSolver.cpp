#include <Board.hpp>
#include <Combination.hpp>
#include <HiddenTupleSolver.hpp>
#include <Result.hpp>

#include <set>

using std::set, std::move, std::to_string;

namespace Sudoku {

// step function - Perform a single step of the Hidden Tuple technique
// And return true if a number is placed in a cell successfully
// Type 0 - Box, 1 - Row, 2 - Column
// Tuple size 1 - Hidden Single, 2 - Hidden Pair, 3 - Hidden Triple, ...
Result HiddenTupleSolver::step(Board &board, int tupleSize, int type) const {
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
        set<int> numSet(nums.begin(), nums.end()); // Set of the numbers in the combination
        vector<int> otherNums;                     // Vector of the other numbers

        // Loop through every number
        for (int num = 0; num < n; ++num) {
            // If the number is not part of the combination, add it to the vector
            if (!numSet.count(num))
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

            // If the number of set bits in the mask is greater than
            // 'tupleSize', then skip to the next region
            if (comb.popCount(mask) != tupleSize)
                continue;

            // If the number of set bits in the other mask
            // is zero, then skip to the next region
            if ((otherMask & mask) == 0)
                continue;

            if (tupleSize == 1) {
                // Loop through every cell in the region
                for (int j = 0; j < n; ++j) {
                    // If the cell is not part of the combination, skip to the next cell
                    if ((mask & (1 << j)) == 0)
                        continue;

                    int num = nums[0];                       // Missing number
                    auto [r, c] = board.getInds(i, j, type); // Coordinates of the cell

                    Result::Step step1;
                    step1.specialRegions[{i, type}] = 1;
                    step1.specialCells[{r, c}] = 4;

                    Result::Step step2 = step1;
                    step1.specialPencils[{r, c, num}] = 7;
                    step2.addedNumbers.emplace_back(r, c, num);

                    Result result(board, getTechniqueName(tupleSize));
                    result.addStep(move(step1));
                    result.addStep(move(step2));
                    return result;
                }

                assert(false);
            }

            Result::Step step1;
            step1.specialRegions[{i, type}] = 1;
            Result::Step step2 = step1;

            // Loop through every cell in the region
            for (int j = 0; j < n; ++j) {
                // If the cell is not part of the combination, skip to the next cell
                if ((mask & (1 << j)) == 0)
                    continue;

                auto [r, c] = board.getInds(i, j, type); // Coordinates of the cell
                step1.specialCells[{r, c}] = 4;
                step2.specialCells[{r, c}] = 4;

                // Loop through every number
                for (int num = 0; num < n; ++num) {
                    // If the number is part of the combination, skip to the next number
                    if (numSet.count(num)) {
                        if (board.pencils[r][c][num]) {
                            step1.specialPencils[{r, c, num}] = 7;
                            step2.specialPencils[{r, c, num}] = 7;
                        }

                        continue;
                    }

                    // Remove the pencil mark of the number in the cell
                    step1.specialPencils[{r, c, num}] = 9;
                    step2.removedPencils.emplace_back(r, c, num);
                }
            }

            Result result(board, getTechniqueName(tupleSize));
            result.addStep(move(step1));
            result.addStep(move(step2));
            return result;
        }
    }

    // If this point is reached, no number was placed in a cell
    return Result();
}

string HiddenTupleSolver::getTechniqueName(int tupleSize) const {
    switch (tupleSize) {
    case 1:
        return "Hidden_Single";

    case 2:
        return "Hidden_Pairs";

    case 3:
        return "Hidden_Triples";

    case 4:
        return "Hidden_Quads";

    default:
        return "Hidden_" + to_string(tupleSize) + "_Tuples";
    }
}

} // namespace Sudoku