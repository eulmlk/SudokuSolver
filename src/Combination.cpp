#include <Combination.hpp>

namespace Sudoku {

// comb function - Generate all combinations of k elements from n
vector<vector<int>> Combination::comb(int n, int k) {
    // If the values of n and k are the same as the previous values
    // return the previously generated result vector
    if (this->n == n && this->k == k)
        return result;

    result.clear(); // Clear the result vector
    vector<int>
        cur;                  // Create a vector to store the current combination (bucket)
    this->n = n, this->k = k; // Set the values of n and k

    // Call the populate function to generate all combinations
    populate(0, cur);

    return result;
}

int Combination::popCount(int num) {
    // Initialize the count to 0
    int count = 0;

    while (num) {
        // Increment the count
        ++count;

        // Unset the least significant bit
        num &= num - 1;
    }

    return count;
}

void Combination::populate(int ind, vector<int> &cur) {
    // If the size of the current combination is equal to k
    // add it to the result vector and return
    if (cur.size() == k) {
        result.push_back(cur);
        return;
    }

    // If all the elements have been considered, return
    if (ind == n)
        return;

    // Add the current index to the current combination
    cur.push_back(ind);
    // Recursively call the populate function with the next index
    populate(ind + 1, cur);

    // Remove the current index from the current combination
    cur.pop_back();
    // Recursively call the populate function with the next index
    populate(ind + 1, cur);
}

} // namespace Sudoku