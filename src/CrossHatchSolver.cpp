#include <Board.hpp>
#include <CrossHatchSolver.hpp>
#include <Result.hpp>

namespace Sudoku {

// step function - Perform a single step of the Cross Hatching technique
// And return true if a number is placed in a cell successfully
// Type 0 - Box, 1 - Row, 2 - Column
Result CrossHatchSolver::step(Board &board, int type) const {
    int n = board.board.size(); // Size of the board

    // Loop through every region
    for (int i = 0; i < n; ++i) {

        // Loop through every number
        for (int num = 0; num < n; ++num) {

            // Check if the number is already present in the region
            // If it is, skip to the next number
            if (type == 0 && board.boxes[i][num] != 0 ||
                type == 1 && board.rows[i][num] != 0 ||
                type == 2 && board.cols[i][num] != 0)
                continue;

            int possible = 0;         // Number of possible cells for the number
            int tarI = -1, tarJ = -1; // Target cell

            Result::Step step1;
            step1.specialRegions[{i, type}] = 1;
            vector<pair<int, int>> cells;

            // Loop through every cell in the region
            for (int j = 0; j < n; ++j) {
                auto [r, c] = board.getInds(i, j, type); // Cell indices
                int box = board.getBox(r, c);            // Box index

                // If the cell is already filled, skip to the next cell
                if (board.board[r][c] != 0)
                    continue;

                // If the number can be placed in the cell, increment the
                // possible count and update the target cell
                if (type == 0 && board.rows[r][num] == 0 &&
                        board.cols[c][num] == 0 ||
                    type == 1 && board.boxes[box][num] == 0 &&
                        board.cols[c][num] == 0 ||
                    type == 2 && board.rows[r][num] == 0 &&
                        board.boxes[box][num] == 0) {
                    ++possible;
                    tarI = r, tarJ = c;
                } else {

                    if (type == 0 && board.rows[r][num] != 0)
                        cells.push_back({r, 1});

                    if (type == 0 && board.cols[c][num] != 0)
                        cells.push_back({c, 2});

                    if (type == 1 && board.boxes[box][num] != 0)
                        cells.push_back({box, 0});

                    if (type == 1 && board.cols[c][num] != 0)
                        cells.push_back({c, 2});

                    if (type == 2 && board.rows[r][num] != 0)
                        cells.push_back({r, 1});

                    if (type == 2 && board.boxes[box][num] != 0)
                        cells.push_back({box, 0});
                }
            }

            // If there is only one possible cell for the number, place the
            // number in the cell and return true
            if (possible == 1) {
                for (auto [reg, tp] : cells) {
                    for (int k = 0; k < n; ++k) {
                        auto [r, c] = board.getInds(reg, k, tp);
                        if (board.board[r][c] == num + 1)
                            step1.specialCells[{r, c}] = 4;
                        else
                            step1.specialCells[{r, c}] = 6;
                    }
                }

                Result::Step step2 = step1;
                step2.addedNumbers.push_back({tarI, tarJ, num});

                Result result(board, "Cross_Hatching");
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