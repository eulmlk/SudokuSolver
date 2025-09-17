#ifndef __SUDOKU_SHUFFLER_HPP__
#define __SUDOKU_SHUFFLER_HPP__

#include <cstdlib>
#include <vector>

using std::vector, std::swap;

namespace Sudoku {

class Shuffler {

public:
    template <typename Type> static void shuffle(vector<Type> &vec) {
        int n = vec.size();

        for (int i = 0; i < n; ++i) {
            int j = i + rand() % (n - i);
            std::swap(vec[i], vec[j]);
        }
    }
};

}; // namespace Sudoku

#endif