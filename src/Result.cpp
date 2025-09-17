#include <Result.hpp>

#include <fstream>

using std::ofstream, std::endl;

namespace Sudoku {

// dummy - Dummy board object
Board Result::dummy;

// apply function - Apply the steps in the result to the board
void Result::apply(int preInd, bool shouldExport) {
    // If there is no progress, return
    if (!madeProgress)
        return;

    // Loop through every step
    int ind = 1;
    for (Step &step : steps) {
        // Apply the added numbers
        for (auto &[r, c, num] : step.addedNumbers) {
            board.setCellp(r, c, num + 1);
            step.specialCells[{r, c}] = 10;
        }

        // Apply the removed pencils
        for (auto &[r, c, num] : step.removedPencils)
            board.pencils[r][c][num] = false;

        // If the special regions are to be exported, export the SVG
        if (!shouldExport)
            continue;

        // Export the SVG
        exportSVG(step, preInd, ind++);
    }
}

vector<vector<int>> Result::getRegionMap(const Step &step) const {
    int n = board.board.size();                         // Size of the board
    vector<vector<int>> colorMap(n, vector<int>(n, 0)); // The color map

    // Loop through every special region
    for (auto [specialRegion, color] : step.specialRegions) {
        auto [region, type] = specialRegion;

        // Depending on the type, add the region to the color map
        for (int i = 0; i < n; ++i) {
            auto [r, c] = board.getInds(region, i, type);
            colorMap[r][c] = color;
        }
    }

    return colorMap;
}

vector<vector<int>> Result::getCellMap(const Step &step) const {
    int n = board.board.size();                         // Size of the board
    vector<vector<int>> colorMap(n, vector<int>(n, 0)); // The color map

    // Loop through every special cell
    for (auto [specialCell, color] : step.specialCells) {
        auto [r, c] = specialCell;

        // Add the cell to the color map
        colorMap[r][c] = color;
    }

    return colorMap;
}

vector<vector<vector<int>>> Result::getPencilMap(const Step &step) const {
    int n = board.board.size(); // Size of the board
    vector<vector<vector<int>>> colorMap(n, vector<vector<int>>(n, vector<int>(n, 0)));

    // Loop through every special pencil
    for (auto [specialPencil, color] : step.specialPencils) {
        auto [r, c, num] = specialPencil;

        // Add the pencil to the color map
        colorMap[r][c][num] = color;
    }

    return colorMap;
}

void Result::exportSVG(const Step &step, int preInd, int ind) const {
    // Name of the SVG file
    string fileName = "Steps/" + std::to_string(preInd) + "_" + techniqueName + "_" + std::to_string(ind) + ".svg";

    ofstream svgFile(fileName); // Open the SVG file
    if (!svgFile.is_open())
        return;

    vector<vector<int>> regionMap = getRegionMap(step);         // To determine the regions to be outlined
    vector<vector<int>> cellMap = getCellMap(step);             // To determine the cells to be outlined
    vector<vector<vector<int>>> pencilMap = getPencilMap(step); // To determine the pencils to be outlined

    // Initialize variables
    const int n = board.board.size(); // Size of the board
    const int dim = 50 * n;           // Dimension of the SVG image
    assert(n > 0);

    int pj = 0;
    while (pj * pj < n)
        ++pj;

    const int unit = 50 / pj; // Dimension of a single cell

    const vector<pair<int, int>> dirs = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}}; // Directions

    // Write the SVG header
    svgFile << "<svg width=\"" << dim << "\" height=\"";
    svgFile << dim << "\" xmlns=\"http://www.w3.org/2000/svg\">" << endl;

    // Write the SVG body
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int bigI = i / board.di, bigJ = j / board.dj;                  // Row and column of the box
            int r = j * 50, c = i * 50;                                    // Coordinates of the cell
            string color = (bigI + bigJ) % 2 == 0 ? "#DDFFFF" : "#FFFFDD"; // Color of the cell
            int box = board.getBox(i, j);                                  // Box of the cell

            // Write the cell
            svgFile << "<rect x=\"" << r << "\" y=\"" << c;
            svgFile << "\" width=\"50\" height=\"50\" ";
            svgFile << "fill=\"" << color
                    << "\" stroke=\"black\" stroke-width=\"1\" />" << endl;
        }
    }

    // Outline the special regions, cells, and pencils
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int r = j * 50, c = i * 50;   // Coordinates of the cell
            int box = board.getBox(i, j); // Box of the cell

            if (cellMap[i][j] != 0) {
                string color = getColor(cellMap[i][j]); // Outline color
                assert(color != "");                    // Check if the color is valid

                // Stroke the cell
                svgFile << "<rect x=\"" << r << "\" y=\"" << c;
                svgFile << "\" width=\"50\" height=\"50\" ";
                svgFile << "fill=\"" << color << "\" stroke=\"black\" ";
                svgFile << "stroke-width=\"1\" />" << endl;
            }

            // Write the numbers
            if (board.board[i][j] != 0) {
                string fill = board.clue[i][j] ? "red" : "black";     // Fill color
                string weight = board.clue[i][j] ? "bold" : "normal"; // Font weight

                svgFile << "<text x=\"" << r + 25 << "\" y=\"" << c + 37
                        << "\" ";
                svgFile << "font-family=\"Verdana\" font-size=\"35\" "
                           "text-anchor=\"middle\" ";
                svgFile << "font-weight=\"" << weight << "\" fill=\"" << fill
                        << "\">";
                svgFile << board.board[i][j] << "</text>" << endl;
            }

            // Write the pencil marks
            else {
                for (int num = 0; num < n; ++num) {
                    if (!board.pencils[i][j][num])
                        continue;

                    int dr = num % pj, dc = num / pj; // Coordinates of the pencil mark
                    dr *= unit;
                    dc *= unit;

                    int x = r + dr + unit / 2, y = c + dc + unit * 0.8;

                    if (pencilMap[i][j][num] != 0) {
                        string color = getColor(pencilMap[i][j][num]); // Outline color
                        assert(color != "");                           // Check if the color is valid

                        // Stroke the pencil mark
                        svgFile << "<rect x=\"" << x - unit / 2 << "\" y=\"" << y - unit * 0.8;
                        svgFile << "\" width=\"" << unit << "\" height=\"" << unit;
                        svgFile << "\" fill=\"" << color << "\" stroke=\"black\" ";
                        svgFile << "stroke-width=\"1\" />" << endl;
                    }

                    svgFile << "<text x=\"" << x << "\" y=\"" << y << "\" ";
                    svgFile << "font-family=\"Verdana\" font-size=\""
                            << 0.8 * unit;
                    svgFile << "\" text-anchor=\"middle\">" << num + 1
                            << "</text>" << endl;
                }
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int r = j * 50, c = i * 50;   // Coordinates of the cell
            int box = board.getBox(i, j); // Box of the cell

            // Write the borders
            for (auto [dr, dc] : dirs) {
                int x = i + dr, y = j + dc;

                if (x < 0 || y < 0 || x >= n || y >= n || box != board.getBox(x, y)) {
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
        }
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int r = j * 50, c = i * 50;   // Coordinates of the cell
            int box = board.getBox(i, j); // Box of the cell

            if (regionMap[i][j] != 0) {
                // Outline the borders
                for (auto [dr, dc] : dirs) {
                    int x = i + dr, y = j + dc;
                    if (x < 0 || y < 0 || x >= n || y >= n || regionMap[x][y] != regionMap[i][j]) {
                        string color = getColor(regionMap[i][j]); // Outline color
                        int stroke = 5;                           // Outline width

                        int px1 = (dr == 0 && dc == 1 ? r + 50 : r); // Coordinates
                        int py1 = (dr == 1 && dc == 0 ? c + 50 : c);
                        int px2 = (dr == 0 && dc == -1 ? r : r + 50);
                        int py2 = (dr == -1 && dc == 0 ? c : c + 50);

                        // Stroke from (px1, py1) to (px2, py2)
                        svgFile << "<path stroke=\"" << color << "\" stroke-width=\"" << stroke << "\" ";
                        svgFile << "d=\"M " << px1 << " " << py1 << " L ";
                        svgFile << px2 << " " << py2 << "\" />" << endl;
                    }
                }
            }
        }
    }

    // Draw the special lines
    for (auto [r1, c1, num1, r2, c2, num2, color] : step.specialLines) {
        int x1 = c1 * 50 + num1 % pj * unit + unit / 2;
        int y1 = r1 * 50 + num1 / pj * unit + unit / 2;
        int x2 = c2 * 50 + num2 % pj * unit + unit / 2;
        int y2 = r2 * 50 + num2 / pj * unit + unit / 2;

        // Stroke the line
        svgFile << "<line x1=\"" << x1 << "\" y1=\"" << y1;
        svgFile << "\" x2=\"" << x2 << "\" y2=\"" << y2;
        svgFile << "\" stroke=\"" << getColor(color) << "\" ";
        svgFile << "stroke-width=\"1\" />" << endl;
    }

    // Close the SVG tag
    svgFile << "</svg>";
}

string Result::getColor(int color) const {
    switch (abs(color)) {
    case 1:
        return "blue";

    case 2:
        return "green";

    case 3:
        return "orange";

    case 4:
        return "yellow";

    case 5:
        return "cyan";

    case 6:
        return "purple";

    case 7:
        return "magenta";

    case 8:
        return "brown";

    case 9:
        return "red";

    case 10:
        return "lime";

    default:
        return "";
    }
}

} // namespace Sudoku
