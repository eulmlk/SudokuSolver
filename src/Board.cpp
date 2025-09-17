#include <Board.hpp>
#include <ExactCoverSovler.hpp>
#include <Shuffler.hpp>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <map>

using std::map, std::sort, std::max;
using std::ofstream, std::ifstream, std::pair, std::ios, std::endl,
    std::to_string;

namespace Sudoku {

// exportSVG function - Write the board to an SVG file
void Board::exportSVG(string fileName) {
    ofstream svgFile(fileName);
    if (!svgFile.is_open())
        return;

    // Initialize variables
    const int n = board.size();                             // Size of the board
    const int dim = 50 * n;                                 // Dimension of the SVG image
    const int unit = 50 / dj;                               // Dimension of a single cell
    const vector<pair<int, int>> dirs = {{0, -1}, {-1, 0}}; // Directions

    // Write the SVG header
    svgFile << "<svg width=\"" << dim << "\" height=\"";
    svgFile << dim << "\" xmlns=\"http://www.w3.org/2000/svg\">" << endl;

    // Write the SVG body
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int bigI = i / di, bigJ = j / dj;                              // Row and column of the box
            int r = j * 50, c = i * 50;                                    // Coordinates of the cell
            string color = (bigI + bigJ) % 2 == 0 ? "#DDFFFF" : "#FFFFDD"; // Color of the cell
            int box = getBox(i, j);                                        // Box of the cell

            // Write the cell
            svgFile << "<rect x=\"" << r << "\" y=\"" << c;
            svgFile << "\" width=\"50\" height=\"50\" ";
            svgFile << "fill=\"" << color
                    << "\" stroke=\"black\" stroke-width=\"1\" />" << endl;

            // Write the borders
            for (auto [dr, dc] : dirs) {
                int x = i + dr, y = j + dc;

                if (x < 0 || y < 0 || x >= n || y >= n || box != getBox(x, y)) {
                    int px1 = (dr == 0 && dc == 1 ? r + 50 : r); // Coordinates
                    int py1 = (dr == 1 && dc == 0 ? c + 50 : c);
                    int px2 = (dr == 0 && dc == -1 ? r : r + 50);
                    int py2 = (dr == -1 && dc == 0 ? c : c + 50);

                    // Stroke from (px1, py1) to (px2, py2)
                    svgFile << "<path stroke=\"black\" stroke-width=\"3\" ";
                    svgFile << "d=\"M " << px1 << " " << py1 << " L ";
                    svgFile << px2 << " " << py2 << "\" />" << endl;
                }
            }

            // Write the numbers
            if (board[i][j] != 0) {
                string fill = clue[i][j] ? "red" : "black";     // Fill color
                string weight = clue[i][j] ? "bold" : "normal"; // Font weight

                svgFile << "<text x=\"" << r + 25 << "\" y=\"" << c + 37
                        << "\" ";
                svgFile << "font-family=\"Verdana\" font-size=\"35\" "
                           "text-anchor=\"middle\" ";
                svgFile << "font-weight=\"" << weight << "\" fill=\"" << fill
                        << "\">";
                svgFile << board[i][j] << "</text>" << endl;
            }

            // Write the pencil marks
            else {
                for (int num = 0; num < n; ++num) {
                    if (!pencils[i][j][num])
                        continue;

                    auto [dc, dr] = getInds(0, num, 0); // Coordinates of the pencil mark
                    dr *= unit;
                    dc *= unit;

                    int x = r + dr + unit / 2, y = c + dc + unit * 0.8;

                    svgFile << "<text x=\"" << x << "\" y=\"" << y << "\" ";
                    svgFile << "font-family=\"Verdana\" font-size=\""
                            << 0.8 * unit;
                    svgFile << "\" text-anchor=\"middle\">" << num + 1
                            << "</text>" << endl;
                }
            }
        }
    }

    svgFile << "</svg>";
}

// exportBIN function - Write the board to a binary file
void Board::exportBIN(string fileName) {
    ofstream binFile(fileName, ios::out | ios::binary);

    if (!binFile.is_open())
        return;

    for (Byte byte : getBytes()) // Write the bytes to the binary file
        binFile.write((char *)&byte, 1);
}

// importBIN function - Read the board from a binary file
void Board::importBIN(string fileName) {
    ifstream binFile(fileName);

    if (!binFile.is_open())
        return;

    Byte byte;

    int n = board.size();                             // Size of the board
    binFile.read(reinterpret_cast<char *>(&byte), 1); // Read the size of the board
    assert(n == byte);                                // Check if the size is correct

    binFile.read(reinterpret_cast<char *>(&byte), 1);

    // Read the board from the binary file
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            binFile.read(reinterpret_cast<char *>(&byte), 1);

            // Set the cell if the byte is not zero
            if (byte != 0) {
                setCell(i, j, byte);
                clue[i][j] = true;
            }
        }
    }
}

// fillPencils function - Fill the pencil marks of the board
void Board::fillPencils() {
    int n = board.size(); // Size of the board

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            // Skip the cell if it is not empty
            if (board[i][j] != 0)
                continue;

            int box = getBox(i, j); // Box of the cell

            // Fill the pencil marks of the cell
            for (int num = 0; num < n; ++num) {
                // Skip the number if it is already in the row, column, or box
                if (rows[i][num] == 0 && cols[j][num] == 0 && boxes[box][num] == 0)
                    pencils[i][j][num] = true;
            }
        }
    }
}

// solve function - Solve the board using algorithms
bool Board::solve(bool reverse) {
    int n = board.size();       // Size of the board
    bool useExactCover = n > 9; // Select the algorithm to use

    // Use the exact cover algorithm if the board is large
    if (useExactCover) {
        ExactCoverSolver solver(*this);

        return solver.solve(reverse);
    }

    // Use the backtracking algorithm if the board is small
    return fillBacktrack(reverse);
}

// fill function - Fill the board with numbers
void Board::fill() {
    // Fill the diagonal boxes of the board
    fillDiags();

    // Fill the remaining cells of the board
    int n = board.size(); // Size of the board

    // If the board's size is 4, try backtracking multiple times
    // until a valid solution is found
    if (n == 4) {
        while (!fillBacktrack(false, true))
            fillDiags();

    }

    // Otherwise, use a single backtracking call
    else {
        fillBacktrack(false, true);
    }
}

// removeCells function - Remove cells from the board to create a puzzle
void Board::removeCells(int removes) {
    int n = board.size();          // Size of the board
    removes = min(removes, n * n); // Number of cells to remove cannot exceed n^2

    vector<pair<int, int>> cells(n * n); // Cells of the board

    // Initialize the cells and the clue matrix
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int k = j + n * i;
            cells[k] = {i, j};
            clue[i][j] = false;
        }
    }

    // Shuffle the cells
    Shuffler::shuffle(cells);

    // Remove the cells from the board
    for (int k = 0; k < n * n; ++k) {
        // Break if enough cells have been removed
        if (removes == 0)
            break;

        auto [i, j] = cells[k]; // Coordinates of the cell
        int num = board[i][j];  // Number in the cell

        // Remove the cell if it is not empty
        resetCell(i, j, num);
        --removes;

        // Check if the board has a unique solution
        Board copy1 = *this;
        if (copy1.solve()) {
            Board copy2 = *this;

            // Both copies should have the same solution
            // If the solution is unique, continue removing cells
            if (copy2.solve(true) && copy1.board == copy2.board)
                continue;
        }

        // If the solution is not unique, restore the cell
        ++removes;
        setCell(i, j, num);
    }

    // Populate the clue matrix
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (board[i][j] != 0)
                clue[i][j] = true;
        }
    }
}

// clear function - Clear the board
void Board::clear() {
    int n = board.size(); // Size of the board

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (board[i][j] != 0)
                resetCell(i, j, board[i][j]);
        }
    }
}

// setCell function - Set a cell in the board
void Board::setCell(int row, int col, int num) {
    board[row][col] = num; // Set the cell to the number

    // Increment the row, column, and box counters
    ++rows[row][num - 1];
    ++cols[col][num - 1];
    ++boxes[getBox(row, col)][num - 1];
}

// setCellp function - Set a cell in the board and update the pencil marks
void Board::setCellp(int row, int col, int num) {
    int n = board.size(); // Size of the board

    for (int i = 0; i < n; i++)
        pencils[row][col][i] = false; // Clear the pencil marks

    for (int i = 0; i < n; i++)
        pencils[i][col][num - 1] = false;

    for (int i = 0; i < n; i++)
        pencils[row][i][num - 1] = false;

    int box = getBox(row, col);
    for (int i = 0; i < n; i++) {
        auto [r, c] = getInds(box, i, 0);
        pencils[r][c][num - 1] = false;
    }

    // Set the cell to the number
    setCell(row, col, num);
}

// resetCell function - Reset a cell in the board
void Board::resetCell(int row, int col, int num) {
    board[row][col] = 0; // Reset the cell to zero

    // Decrement the row, column, and box counters
    --rows[row][num - 1];
    --cols[col][num - 1];
    --boxes[getBox(row, col)][num - 1];
}

// generate function - Generate a Sudoku puzzle and its solution
void Board::generate(string puzName, string solName, int removes) {
    // Fill the board and remove cells to create a puzzle
    fill();
    removeCells(removes);

    // Export the puzzle and its solution to SVG files
    exportSVG(puzName);
    fillBacktrack(0, 0);
    exportSVG(solName);
}

// getInds function - Get the indices of a cell in the board
pair<int, int> Board::getInds(int region, int index, int type) {
    // Type 0 means box, type 1 means row, and type 2 means column

    // If the type is box, calculate the row and column of the cell
    if (type == 0) {
        int r = region / di * di, c = region % di * dj;
        int dr = index / dj, dc = index % dj;
        return {r + dr, c + dc};
    }

    if (type == 1)
        return {region, index};

    return {index, region};
}

// getRegion function - Get the region of a cell in the board
int Board::getRegion(int row, int col, int type) {
    // Again, type 0 means box, type 1 means row, and type 2 means column
    if (type == 0)
        return getBox(row, col);

    if (type == 1)
        return row;

    return col;
}

// getBox function - Get the box of a cell in the board
int Board::getBox(int row, int col) {
    int bigI = row / di, bigJ = col / dj;
    return bigJ + bigI * di;
}

// init function - Initialize the board by calculating the box dimensions
void Board::init() {
    // To calculate the box dimensions, find the factors of the board size
    vector<int> factors = {1};

    int i = 2, n = board.size();
    while (i * i <= n) {
        if (n % i == 0)
            factors.push_back(i);

        i += 1;
    }

    // The box dimensions is (di x dj)
    di = factors.back(); // The closest factor to the square root
    dj = n / di;         // The other factor
}

// isValid function - Check if the board is valid by checking
// that each number appears exactly once in each row, column, and box
bool Board::isValid() {
    int n = board.size(); // Size of the board

    // Check each row, column, and box
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int val = board[i][j] - 1;
            int box = getBox(i, j);

            if (rows[i][val] != 1 || cols[j][val] != 1 || boxes[box][val] != 1)
                return false;
        }
    }

    return true;
}

// maxTupleSize function - Get the maximum tuple size of the board for solving algorithms
int Board::maxTupleSize() {
    int n = board.size(); // Size of the board
    int maxSize = 0;      // Maximum tuple size

    // Loop through every region type
    for (int type = 0; type < 3; ++type) {
        // Loop through every region
        for (int i = 0; i < n; ++i) {
            int count = 0; // Number of empty cells in the region

            // Loop through every cell in the region
            for (int j = 0; j < n; ++j) {
                auto [r, c] = getInds(i, j, type); // Coordinates of the cell

                // Increment the count if the cell is empty
                if (board[r][c] == 0)
                    ++count;
            }

            // Update the maximum tuple size
            maxSize = max(maxSize, count);
        }
    }

    // Return the maximum tuple size divided by 2
    return maxSize / 2;
}

// fillDiags function - Fill the diagonal boxes of the board
void Board::fillDiags() {
    // Clear the board
    clear();

    int n = board.size(); // Size of the board

    int r = 0, c = 0;
    for (int j = 0; j < di; ++j) {
        vector<int> nums(n); // The numbers to fill the diagonal box
        for (int i = 0; i < n; ++i)
            nums[i] = i + 1;

        // Randomly shuffle the numbers
        Shuffler::shuffle(nums);

        // Fill the diagonal box with the shuffled numbers
        for (int i = 0; i < n; ++i) {
            int dr = i / dj, dc = i % dj;
            int x = r + dr, y = c + dc;

            setCell(x, y, nums[i]);
        }

        r += di;
        c += dj;
    }
}

// fillBacktrack function - Fill the board using backtracking
bool Board::fillBacktrack(bool reverse, bool random) {
    int n = board.size();         // Size of the board
    vector<pair<int, int>> cells; // Cells of the board

    // Initialize the cells of the board
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (board[i][j] != 0)
                continue;

            cells.emplace_back(i, j);
        }
    }

    // Fill the board using backtracking
    return fillBacktrack(cells, 0, reverse, random);
}

// fillBacktrack function (overloaded) - Fills the board in
// a specific order using backtracking
bool Board::fillBacktrack(const vector<pair<int, int>> &cells, int ind,
                          bool reverse, bool random) {

    int n = board.size(); // Size of the board

    // If all cells are filled, return true
    if (ind == cells.size())
        return true;

    auto [r, c] = cells[ind]; // Coordinates of the cell
    int box = getBox(r, c);   // Box of the cell

    // Initialize the numbers to fill the cell
    vector<int> nums(n);
    for (int i = 0; i < n; ++i)
        nums[i] = i;

    // If 'random' is true, shuffle the numbers
    if (random)
        Shuffler::shuffle(nums);

    // If 'reverse' is true, reverse the numbers
    if (reverse)
        std::reverse(nums.begin(), nums.end());

    // Fill the cell using backtracking
    for (int num : nums) {
        // Skip the number if it is already in the row, column, or box
        if (rows[r][num] || cols[c][num] || boxes[box][num])
            continue;

        // Set the cell to the number and proceed to the next cell
        setCell(r, c, num + 1);

        // If the board is filled, return true
        if (fillBacktrack(cells, ind + 1, reverse, random))
            return true;

        // Otherwise, reset the cell and try the next number
        resetCell(r, c, num + 1);
    }

    return false;
}

// getBytes function - Get the bytes of the board
vector<Board::Byte> Board::getBytes() {
    int n = board.size(); // Size of the board
    int size = n * n + 2; // Size of the byte vector
    vector<Byte> result(size);

    result[0] = n; // First byte is the size of the board
    result[1] = 0; // Second byte is type of the board
    int ind = 2;

    // Fill the byte vector with the board
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j)
            result[ind++] = board[i][j];
    }

    return result;
}

} // namespace Sudoku
