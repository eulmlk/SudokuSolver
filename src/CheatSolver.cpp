#include <Board.hpp>
#include <CheatSolver.hpp>
#include <Result.hpp>
#include <Shuffler.hpp>

using std::move;

namespace Sudoku {

// step function - Perform a single step of the last resort technique (Cheating)
Result CheatSolver::step(Board &board) const {
    Board board2 = board; // Copy the board
    board2.solve();       // Solve the copied board

    int n = board.board.size(); // Size of the board
    // Generate two permutation of the numbers
    vector<int> perm1(n), perm2(n);
    for (int i = 0; i < n; ++i)
        perm1[i] = i, perm2[i] = i;

    Shuffler::shuffle(perm1); // Shuffle the permutations
    Shuffler::shuffle(perm2); // Shuffle the permutations

    int maxCount = -1, r = -1, c = -1; // Maximum count and its coordinates

    // Find the cell with the maximum number of pencil marks
    for (int i : perm1) {
        for (int j : perm2) {

            // If the cell is not empty, skip to the next cell
            if (board.board[i][j] != 0)
                continue;

            int count = 0; // Number of pencil marks in the cell

            // Loop through every number and count the pencil marks
            for (int num = 0; num < n; ++num) {
                if (board.pencils[i][j][num])
                    ++count;
            }

            // If the count is greater than the maximum count, update the maximum count and its coordinates
            if (count > maxCount) {
                maxCount = count;
                r = i, c = j;
            }
        }
    }

    if (maxCount == -1)
        return Result();

    vector<int> pencilMarks; // Pencil marks in the cell excluding the solution
    for (int num = 0; num < n; ++num) {
        if (num == board2.board[r][c] - 1)
            continue;

        if (board.pencils[r][c][num])
            pencilMarks.push_back(num);
    }

    if (pencilMarks.empty())
        return Result();

    int toRemove = pencilMarks[rand() % pencilMarks.size()]; // Randomly select a pencil mark to remove

    Result::Step step1; // Create the steps
    step1.specialCells[{r, c}] = 8;
    step1.specialPencils[{r, c, toRemove}] = 6;

    Result::Step step2;
    step2.removedPencils.emplace_back(r, c, toRemove);

    Result result(board, "Cheating"); // Create the result
    result.addStep(move(step1));
    result.addStep(move(step2));
    return result;
}

} // namespace Sudoku