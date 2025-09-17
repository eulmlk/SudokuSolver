#ifndef __SUDOKU_BOARD_CPP__
#define __SUDOKU_BOARD_CPP__

#include <cassert>
#include <string>
#include <vector>

using std::pair;
using std::vector, std::string, std::min, std::max;

namespace Sudoku {

class Board {

public:
    Board() : Board(9) {}

    Board(int size)
        : board(size, vector(size, 0)),
          pencils(size, vector(size, vector(size, false))),
          clue(size, vector(size, false)),
          rows(size, vector(size, 0)),
          cols(size, vector(size, 0)),
          boxes(size, vector(size, 0)) { init(); }

    Board(int size, int di, int dj)
        : board(size, vector(size, 0)),
          di(min(di, dj)), dj(max(di, dj)),
          pencils(size, vector(size, vector(size, false))),
          clue(size, vector(size, false)),
          rows(size, vector(size, 0)),
          cols(size, vector(size, 0)),
          boxes(size, vector(size, 0)) { assert(di * dj == size); }

    ~Board() {}

    void exportSVG(string fileName);
    void exportBIN(string fileName);
    void importBIN(string fileName);

    void fillPencils();
    bool solve(bool reverse = false);

    void fill();
    void removeCells(int removes);
    void clear();

    void setCell(int row, int col, int num);
    void setCellp(int row, int col, int num);
    void resetCell(int row, int col, int num);

    void generate(string puzName, string solName, int removes = 100000);

    bool isValid();
    int maxTupleSize();

private:
    typedef unsigned char Byte;

private:
    pair<int, int> getInds(int region, int index, int type);
    int getRegion(int row, int col, int type);
    int getBox(int row, int col);

    void init();

    void fillDiags();
    bool fillBacktrack(bool reverse = false, bool random = false);
    bool fillBacktrack(const vector<pair<int, int>> &cells, int ind, bool reverse, bool random);

    vector<Byte> getBytes();

private:
    vector<vector<int>> board, rows, cols, boxes;
    vector<vector<bool>> clue;
    vector<vector<vector<bool>>> pencils;
    int di, dj;

private:
    friend class FullHouseSolver;
    friend class CrossHatchSolver;
    friend class NakedSingleSolver;
    friend class HiddenTupleSolver;
    friend class NakedTupleSolver;
    friend class LockedCandidSolver;
    friend class FishSolver;
    friend class ExactCoverSolver;
    friend class Result;
    friend class CheatSolver;
    friend class ColorSolver;
};

} // namespace Sudoku

#endif
