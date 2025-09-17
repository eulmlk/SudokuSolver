#include <Board.hpp>
#include <LockedCandidSolver.hpp>
#include <Result.hpp>

#include <set>

using std::set;

namespace Sudoku {

// step function - Perform a single step of the Locked Candidates technique
// And return true if a number is removed from a cell successfully
// Type 0 - Box, 1 - Row, 2 - Column
Result LockedCandidSolver::step(Board &board, int from, int to) const {
    int n = board.board.size(); // Size of the board

    // Loop through every region of 'from' type
    for (int i = 0; i < n; ++i) {

        // Loop through every number
        for (int num = 0; num < n; ++num) {
            set<int> uniques; // Set of unique regions of 'to' type that contains the current number

            // Loop through every cell in the region
            for (int j = 0; j < n; ++j) {
                auto [r, c] = board.getInds(i, j, from); // Cell indices

                // If the number is present in the cell, add the region of 'to'
                // type that contains the cell to the set of unique regions
                if (board.pencils[r][c][num])
                    uniques.insert(board.getRegion(r, c, to));
            }

            // If the number is present in more than one region of 'to' type,
            // skip to the next number
            if (uniques.size() != 1)
                continue;

            // Get the region of 'to' type that contains the number
            int val = *uniques.begin();
            bool removed = false;

            Result::Step step1; // First step to be added to the result
            step1.specialRegions[{i, from}] = 1;
            step1.specialRegions[{val, to}] = 1;
            Result::Step step2 = step1; // Second step to be added to the result

            // Loop through every cell in the region
            for (int j = 0; j < n; ++j) {
                auto [r, c] = board.getInds(val, j, to); // Cell indices

                // If the cell is in the region of 'from' type, skip to the next cell
                int ind = board.getRegion(r, c, from);
                if (i == ind) {
                    step1.specialCells[{r, c}] = 4;
                    step1.specialPencils[{r, c, num}] = 7;
                    step2.specialCells[{r, c}] = 4;
                    step2.specialPencils[{r, c, num}] = 7;
                    continue;
                }

                // If the number is present in the cell, remove the number from
                // the cell and set the removed flag to true
                if (board.pencils[r][c][num]) {
                    removed = true;
                    step1.specialPencils[{r, c, num}] = 9;
                    step2.removedPencils.push_back({r, c, num});
                }
            }

            // If a number was removed from a cell, return true
            if (removed) {
                Result result(board, "Locked_Candidates");
                result.addStep(std::move(step1));
                result.addStep(std::move(step2));
                return result;
            }
        }
    }

    // If this point is reached, no number (or pencil mark) was removed from a cell
    return Result();
}

} // namespace Sudoku