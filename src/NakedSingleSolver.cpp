#include <Board.hpp>
#include <NakedSingleSolver.hpp>
#include <Result.hpp>

namespace Sudoku {

// step function - Perform a single step of the Naked Single technique
Result NakedSingleSolver::step(Board &board) const {
    int n = board.board.size(); // Size of the board

    // Loop through every cell in the board
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            // If the cell is already filled, skip to the next cell
            if (board.board[i][j] != 0)
                continue;

            int possible = 0;             // Number of possible numbers for the cell
            int missing = -1;             // Missing number
            int box = board.getBox(i, j); // Box index of the cell

            // Loop through every number
            for (int num = 0; num < n; ++num) {
                // If the number is not present in the row, column or box
                // increment the possible count and update the missing number
                if (board.rows[i][num] == 0 && board.cols[j][num] == 0 &&
                    board.boxes[box][num] == 0) {
                    ++possible;
                    missing = num;
                }
            }

            // If there is only one possible number for the cell, place the
            // number in the cell and return true
            if (possible == 1) {
                Result::Step step1;
                step1.specialRegions[{box, 0}] = 1;
                step1.specialRegions[{i, 1}] = 1;
                step1.specialRegions[{j, 2}] = 1;

                Result::Step step2 = step1;
                step2.addedNumbers.push_back({i, j, missing});

                Result result(board, "Naked_Single");
                result.addStep(std::move(step1));
                result.addStep(std::move(step2));

                return result;
            }
        }
    }

    // If this point is reached, no number was placed in a cell
    return Result();
}

} // namespace Sudoku