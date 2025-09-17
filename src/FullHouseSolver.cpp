#include <Board.hpp>
#include <FullHouseSolver.hpp>
#include <Result.hpp>

#include <cassert>

using std::move;

namespace Sudoku {

// step function - Perform a single step of the Full House technique
// And return true if a number is placed in a cell successfully
// Type 0 - Box, 1 - Row, 2 - Column
Result FullHouseSolver::step(Board &board, int type) const {
    int n = board.board.size(); // Size of the board

    // Loop through every region
    for (int i = 0; i < n; ++i) {
        int count = 0;    // The number of filled cells in the region
        int missing = -1; // The missing number in the region

        // Loop through every cell in the region
        for (int j = 0; j < n; ++j) {
            // Depending on the type, increment the count with the number
            // of the cell and update the missing number

            if (type == 0) {
                assert(board.boxes[i][j] <= 1);
                count += board.boxes[i][j];
                if (board.boxes[i][j] == 0)
                    missing = j;
            } else if (type == 1) {
                assert(board.rows[i][j] <= 1);
                count += board.rows[i][j];
                if (board.rows[i][j] == 0)
                    missing = j;
            } else {
                assert(board.cols[i][j] <= 1);
                count += board.cols[i][j];
                if (board.cols[i][j] == 0)
                    missing = j;
            }
        }

        // If there is only one missing number in the region, place the
        // number in the missing cell and return true
        if (count == n - 1) {
            // Find the missing cell and place the missing number
            for (int j = 0; j < n; ++j) {
                auto [r, c] = board.getInds(i, j, type);
                if (board.board[r][c] != 0)
                    continue;

                Result::Step step1;                  // The first step to be added to the result
                step1.specialRegions[{i, type}] = 1; // Mark the region as special

                Result::Step step2 = step1;                    // The second step to be added to the result
                step2.addedNumbers.push_back({r, c, missing}); // Add the number to the cell

                Result result(board, "Full_House"); // Create a result object
                result.addStep(move(step1));        // Add the step to the result
                result.addStep(move(step2));        // Add the step to the result
                return result;
            }
        }
    }

    // If this point is reached, no number was placed in a cell
    return Result();
}

} // namespace Sudoku