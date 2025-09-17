#ifndef __SUDOKU_RESULT_HPP__
#define __SUDOKU_RESULT_HPP__

#include <map>
#include <string>
#include <tuple>
#include <vector>

#include <Board.hpp>

using std::string, std::tuple, std::vector, std::map, std::pair;

namespace Sudoku {

class Result {

public:
    struct Step {
        vector<tuple<int, int, int>> addedNumbers;
        vector<tuple<int, int, int>> removedPencils;
        map<pair<int, int>, int> specialRegions, specialCells;
        map<tuple<int, int, int>, int> specialPencils;
        vector<tuple<int, int, int, int, int, int, int>> specialLines;
    };

    Result() : madeProgress(false), board(dummy) {}
    Result(Board &board, string techniqueName) : board(board), techniqueName(techniqueName), madeProgress(true) {}

    bool progress() const { return madeProgress; }
    void addStep(Step &&step) { steps.push_back(step); }

    void apply(int preInd, bool shouldExport = false);

private:
    static Board dummy;

    vector<vector<int>> getRegionMap(const Step &step) const;
    vector<vector<int>> getCellMap(const Step &step) const;
    vector<vector<vector<int>>> getPencilMap(const Step &step) const;
    void exportSVG(const Step &step, int preInd, int ind) const;

    string getColor(int color) const;

private:
    Board &board;
    bool madeProgress;
    vector<Step> steps;
    string techniqueName;
};

} // namespace Sudoku

#endif