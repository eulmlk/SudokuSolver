#include <Board.hpp>
#include <ColorSolver.hpp>
#include <Result.hpp>

#include <map>
#include <set>
#include <stack>

using std::set, std::map, std::move, std::to_string, std::stack;

namespace Sudoku {

// step function - Perform a single step of the Simple Coloring technique
Result ColorSolver::step(Board &board) const {
    int n = board.board.size(); // Size of the board

    // Loop through every number
    for (int num = 0; num < n; ++num) {

        // Initialize variables
        set<int> nodes;              // Set of nodes in the graph
        map<int, vector<int>> graph; // The graph (adjacency list)
        map<int, int> colors;        // The color of each node
        map<int, int> parent;        // The parent of each node

        // Loop through every region type
        for (int type = 0; type < 3; ++type) {

            // Loop through every region of the type
            for (int i = 0; i < n; ++i) {
                vector<pair<int, int>> occurences; // The occurences of the number in the region
                bool valid = true;                 // Whether the region is valid

                // Loop through every cell of the region
                for (int j = 0; j < n; ++j) {
                    auto [r, c] = board.getInds(i, j, type); // Coordinates of the cell

                    // If the number is already present in the region, the region is invalid
                    if (board.board[r][c] == num) {
                        valid = false;
                        break;
                    }

                    // If the cell is not empty, skip to the next cell
                    if (board.board[r][c] != 0)
                        continue;

                    // If the number is a pencil mark in the cell, add the cell to the occurences
                    if (board.pencils[r][c][num])
                        occurences.emplace_back(r, c);
                }

                // If the region is invalid, skip to the next region
                if (!valid)
                    continue;

                // If the number appears in the region exactly twice, this implies a
                // strong link between the two cells, so add the link to the graph
                if (occurences.size() == 2) {
                    // The coordinates of the two cells
                    auto [r1, c1] = occurences[0];
                    auto [r2, c2] = occurences[1];

                    // The nodes corresponding to the two cells
                    int node1 = r1 * n + c1;
                    int node2 = r2 * n + c2;

                    // Add the nodes to the set
                    nodes.insert(node1);
                    nodes.insert(node2);

                    // Add an edge between the two nodes
                    graph[node1].push_back(node2);
                    graph[node2].push_back(node1);
                }
            }
        }

        // If there are no nodes in the graph, skip to the next number
        if (nodes.empty())
            continue;

        // Use Depth First Search to color the nodes
        for (int node : nodes) {
            if (colors.count(node))
                continue;

            stack<int> stack;

            stack.push(node);
            parent[node] = node;
            colors[node] = 1;

            while (stack.size()) {
                int cur = stack.top();
                stack.pop();

                for (int next : graph[cur]) {
                    if (colors.count(next))
                        continue;

                    colors[next] = 3 - colors[cur];
                    parent[next] = node;
                    stack.push(next);
                }
            }
        }

        set<pair<int, int>> badColors;

        for (int node : nodes) {
            int par = parent[node], color = colors[node];
            int r = node / n, c = node % n;
            int row = r, col = c, box = board.getBox(r, c);

            for (int j = 0; j < n; ++j) {
                auto [bx, by] = board.getInds(box, j, 0);
                auto [rx, ry] = board.getInds(row, j, 1);
                auto [cx, cy] = board.getInds(col, j, 2);

                if (bx != r && by != c) {
                    int bn = bx * n + by;
                    if (colors.contains(bn) && colors[bn] == color && parent[bn] == par)
                        badColors.emplace(par, color);
                }

                if (rx != r && ry != c) {
                    int rn = rx * n + ry;
                    if (colors.contains(rn) && colors[rn] == color && parent[rn] == par)
                        badColors.emplace(par, color);
                }

                if (cx != r && cy != c) {
                    int cn = cx * n + cy;
                    if (colors.contains(cn) && colors[cn] == color && parent[cn] == par)
                        badColors.emplace(par, color);
                }
            }
        }

        if (badColors.empty())
            continue;

        Result::Step step1;
        Result::Step step2;

        for (int node : nodes) {
            int par = parent[node], color = colors[node];
            int r = node / n, c = node % n;

            if (badColors.contains({par, color})) {
                step1.specialPencils[{r, c, num}] = 9;
                step2.removedPencils.emplace_back(r, c, num);
            } else if (colors[node] == 1) {
                step1.specialPencils[{r, c, num}] = 4;
                step2.specialPencils[{r, c, num}] = 4;
            } else {
                step1.specialPencils[{r, c, num}] = 7;
                step2.specialPencils[{r, c, num}] = 7;
            }

            for (int next : graph[node]) {
                int r1 = node / n, c1 = node % n;
                int r2 = next / n, c2 = next % n;

                step1.specialLines.push_back({r1, c1, num, r2, c2, num, 1});
                step2.specialLines.push_back({r1, c1, num, r2, c2, num, 1});
            }
        }

        Result result(board, "Simple_Coloring");
        result.addStep(move(step1));
        result.addStep(move(step2));
        return result;
    }

    return Result();
}

} // namespace Sudoku