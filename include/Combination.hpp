#ifndef __SUDOKU_COMBINATION_CPP__
#define __SUDOKU_COMBINATION_CPP__

#include <vector>

using std::vector;

namespace Sudoku {

class Combination {

public:
    vector<vector<int>> comb(int n, int k);

    int popCount(int num);
    int lsb(int num);

private:
    void populate(int ind, vector<int> &cur);

private:
    int n = -1, k = -1;
    vector<vector<int>> result;
};

} // namespace Sudoku

#endif