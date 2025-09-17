#ifndef __SUDOKU_JIGSAW_BOARD_CPP__
#define __SUDOKU_JIGSAW_BOARD_CPP__

#include <cassert>
#include <string>
#include <vector>

using std::pair;
using std::vector, std::string, std::min, std::max;

namespace Sudoku {

class JigsawBoard {

public:
    JigsawBoard(int size);
    ~JigsawBoard() {}

    void randRegions();

    void exportSVG(string fileName);
    void exportBIN(string fileName);
    void importBIN(string fileName);

    void fillPencils();
    void solve();

    void fill();
    void removeCells(int removes);
    void clear();

    void setCell(int row, int col, int num);
    void setCellp(int row, int col, int num);
    void resetCell(int row, int col, int num);

    void generate(string puzName, string solName, int removes = 100000);

    bool isValid();

private:
    typedef unsigned char Byte;

private:
    pair<int, int> getInds(int region, int index, int type);
    int getBox(int row, int col);

    void init();
    void initRegions();

    bool fillBacktrack(int i, int j, bool reverse = false, bool random = false);

    void swapCells();
    bool swapCells(int row1, int col1, int row2, int col2);
    bool isRegionValid(int row, int col);

    vector<Byte> getBytes();

private:
    vector<vector<int>> board, rows, cols, boxes, regions;
    vector<vector<pair<int, int>>> inds;
    vector<vector<bool>> clue;
    vector<vector<vector<bool>>> pencils;
    int pi, pj;

private:
    friend class FullHouseSolver;
    friend class CrossHatchSolver;
    friend class NakedSingleSolver;
    friend class HiddenTupleSolver;
    friend class NakedTupleSolver;
    friend class LockedCandidSolver;
};

} // namespace Sudoku

#endif
