#include <JigsawBoard.hpp>
#include <Shuffler.hpp>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <set>
#include <stack>

using std::ofstream, std::ifstream, std::pair, std::ios, std::endl,
    std::to_string;
using std::stack, std::set;

namespace Sudoku {

static const vector<pair<int, int>> dirs = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}};

// JigsawBoard constructor - Initialize the board with the given size
JigsawBoard::JigsawBoard(int size)
    : board(size, vector(size, 0)),
      pencils(size, vector(size, vector(size, false))),
      clue(size, vector(size, false)), regions(size, vector(size, 0)),
      rows(size, vector(size, 0)), cols(size, vector(size, 0)),
      boxes(size, vector(size, 0)) {

    init();
    initRegions();
}

// randRegions function - Randomly generate jigsaw regions for the board
void JigsawBoard::randRegions() {
    int n = board.size();  // Size of the board
    int count = n * n / 3; // Number of swaps

    // Randomly swap the regions
    while (count--)
        swapCells();
}

// exportSVG function - Export the board to an SVG file
void JigsawBoard::exportSVG(string fileName) {
    ofstream svgFile(fileName);
    if (!svgFile.is_open())
        return;

    const int n = board.size();                             // Size of the board
    const int dim = 50 * n;                                 // Dimension of the SVG image
    const int unit = 50 / pj;                               // Dimension of a single cell
    const vector<pair<int, int>> dirs = {{0, -1}, {-1, 0}}; // Directions

    // Write the SVG header
    svgFile << "<svg width=\"" << dim << "\" height=\"";
    svgFile << dim << "\" xmlns=\"http://www.w3.org/2000/svg\">" << endl;

    // Write the SVG body
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int box = getBox(i, j);                                           // Box of the cell
            int r = j * 50, c = i * 50;                                       // Coordinates of the cell
            string color = "hsl(" + to_string(box * 360 / n) + ", 50%, 75%)"; // Color of the cell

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

                    auto [dc, dr] = getInds(0, num, 0);
                    dr *= unit;
                    dc *= unit;

                    int x = r + dr + unit / 2, y = c + dc + unit * 0.8; // Coordinates of the pencil mark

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

// exportBIN function - Export the board to a binary file
void JigsawBoard::exportBIN(string fileName) {
    ofstream binFile(fileName, ios::out | ios::binary);

    if (!binFile.is_open())
        return;

    for (Byte byte : getBytes()) // Write the bytes to the binary file
        binFile.write((char *)&byte, 1);
}

// importBIN function - Read the board from a binary file
void JigsawBoard::importBIN(string fileName) {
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

            // Set the cell to the number if the byte is not zero
            if (byte != 0) {
                setCell(i, j, byte);
                clue[i][j] = true;
            }
        }
    }
}

// fillPencils function - Fill the pencil marks of the board
void JigsawBoard::fillPencils() {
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

void JigsawBoard::solve() { fillBacktrack(0, 0); }

// fill function - Fill the board with a valid Sudoku puzzle
void JigsawBoard::fill() {
    clear();
    fillBacktrack(0, 0, false, true);
}

// removeCells function - Remove cells from the board to create a puzzle
void JigsawBoard::removeCells(int removes) {
    int n = board.size();          // Size of the board
    removes = min(removes, n * n); // Number of cells to remove cannot exceed n^2

    vector<pair<int, int>> cells(n * n); // Cells of the board

    // Initialize the cells and clue matrix
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int k = j + n * i;
            cells[k] = {i, j};
            clue[i][j] = false;
        }
    }

    // Shuffle the cells
    Shuffler::shuffle(cells);

    // Remove the cells
    for (int k = 0; k < n * n; ++k) {
        // Break if enough cells are removed
        if (removes == 0)
            break;

        auto [i, j] = cells[k]; // Coordinates of the cell
        int num = board[i][j];  // Number in the cell

        // Remove the cell if it is not empty
        resetCell(i, j, num);
        --removes;

        // Check if the board has a unique solution
        JigsawBoard copy1 = *this;
        if (copy1.fillBacktrack(0, 0)) {
            JigsawBoard copy2 = *this;

            // Both copies should have the same solution
            // If the solution is unique, continue removing cells
            if (copy2.fillBacktrack(0, 0, true) && copy1.board == copy2.board)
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
void JigsawBoard::clear() {
    int n = board.size(); // Size of the board

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (board[i][j] != 0)
                resetCell(i, j, board[i][j]);
        }
    }
}

// setCell function - Set a cell in the board
void JigsawBoard::setCell(int row, int col, int num) {
    board[row][col] = num; // Set the cell to the number

    // Increment the row, column, and box counters
    ++rows[row][num - 1];
    ++cols[col][num - 1];
    ++boxes[getBox(row, col)][num - 1];
}

// setCellp function - Set a cell in the board with pencil marks
void JigsawBoard::setCellp(int row, int col, int num) {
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
void JigsawBoard::resetCell(int row, int col, int num) {
    board[row][col] = 0; // Reset the cell to zero

    // Decrement the row, column, and box counters
    --rows[row][num - 1];
    --cols[col][num - 1];
    --boxes[getBox(row, col)][num - 1];
}

// generate function - Generate a Sudoku puzzle and solution
void JigsawBoard::generate(string puzName, string solName, int removes) {
    // Fill the board and remove cells to create a puzzle
    fill();
    removeCells(removes);

    // Export the puzzle and solution to SVG files
    exportSVG(puzName);
    fillBacktrack(0, 0);
    exportSVG(solName);
}

// getInds function - Get the indices of a cell in a region
pair<int, int> JigsawBoard::getInds(int region, int index, int type) {
    // Type 0 means box (jigsaw region), 1 means row, 2 means column
    if (type == 0) {
        return {0, 0};
    }

    if (type == 1)
        return {region, index};

    return {index, region};
}

// getBox function - Get the box of a cell
int JigsawBoard::getBox(int row, int col) { return regions[row][col]; }

void JigsawBoard::init() {
    vector<int> factors = {1};

    int i = 2, n = board.size();
    while (i * i <= n) {
        if (n % i == 0)
            factors.push_back(i);

        i += 1;
    }

    pi = factors.back();
    pj = n / pi;
}

void JigsawBoard::initRegions() {
    int n = board.size();

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int bigI = i / pi, bigJ = j / pj;
            regions[i][j] = bigJ + bigI * pi;
        }
    }
}

bool JigsawBoard::isValid() {
    int n = board.size();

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

bool JigsawBoard::fillBacktrack(int i, int j, bool reverse, bool random) {
    int n = board.size();
    if (i == n)
        return true;

    if (j == n)
        return fillBacktrack(i + 1, 0, reverse, random);

    if (board[i][j] != 0)
        return fillBacktrack(i, j + 1, reverse, random);

    int box = getBox(i, j);
    vector<int> nums(n);
    for (int k = 0; k < n; ++k)
        nums[k] = k + 1;

    if (random)
        Shuffler::shuffle(nums);

    if (reverse)
        std::reverse(nums.begin(), nums.end());

    for (int num : nums) {
        if (rows[i][num - 1] >= 1 || cols[j][num - 1] >= 1 ||
            boxes[box][num - 1] >= 1)
            continue;

        setCell(i, j, num);

        if (fillBacktrack(i, j + 1, reverse, random))
            return true;

        resetCell(i, j, num);
    }

    return false;
}

// swapCells function - Swap the regions of two randomly picked cells
void JigsawBoard::swapCells() {
    int n = board.size(); // Size of the board

    int row1, row2, col1, col2;
    do {
        row1 = rand() % n, col1 = rand() % n;
        row2 = rand() % n, col2 = rand() % n;
    } while (!swapCells(row1, col1, row2, col2));
}

// swapCells function - Swap the regions of two provided cells
bool JigsawBoard::swapCells(int row1, int col1, int row2, int col2) {
    if (row1 == row2 && col1 == col2 || regions[row1][col1] == regions[row2][col2])
        return false;

    swap(regions[row1][col1], regions[row2][col2]);

    if (isRegionValid(row1, col1) && isRegionValid(row2, col2))
        return true;

    swap(regions[row1][col1], regions[row2][col2]);
    return false;
}

// isRegionValid function - Check if a region is valid
bool JigsawBoard::isRegionValid(int row, int col) {
    int n = board.size();        // Size of the board
    int reg = regions[row][col]; // Region of the cell

    stack<pair<int, int>> stack;
    set<pair<int, int>> visited;

    stack.emplace(row, col);
    visited.emplace(row, col);
    int count = 0;

    while (stack.size()) {
        auto [r, c] = stack.top();
        stack.pop();
        ++count;

        for (auto [dr, dc] : dirs) {
            int x = r + dr, y = c + dc;

            if (x < 0 || y < 0 || x >= n || y >= n || regions[x][y] != reg || visited.contains({x, y}))
                continue;

            stack.emplace(x, y);
            visited.emplace(x, y);
        }
    }

    return count == n;
}

vector<JigsawBoard::Byte> JigsawBoard::getBytes() {
    int n = board.size();
    int size = n * n + 2;
    vector<Byte> result(size);

    result[0] = n;
    result[1] = 0;
    int ind = 2;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j)
            result[ind++] = board[i][j];
    }

    return result;
}

} // namespace Sudoku
