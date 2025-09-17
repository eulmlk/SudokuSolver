# Sudoku Generator and Solver

This project is a C++ Sudoku generator and solver. It can create unique Sudoku puzzles and solve them using a variety of techniques. It also includes tools for visualizing the solving process.

## Puzzle Generation

The generation of a new Sudoku puzzle follows a two-step process. First, a complete and valid Sudoku grid is constructed using a backtracking algorithm. This ensures that the final puzzle is solvable and adheres to the rules of Sudoku.

Once a solved grid is available, the generator begins to strategically remove numbers from the grid. After each number is removed, the puzzle is checked to ensure that it still has a unique solution. This is a critical step to guarantee that the puzzle is well-posed and does not have multiple valid solutions.

The number of cells removed from the grid determines the difficulty of the puzzle. By controlling this parameter, it is possible to generate puzzles that range from easy to very challenging.

## Features

The solver implements the following Sudoku solving techniques:

-   **Full House:** Finds cells that are the only possible place for a number in a row, column, or box.
-   **Cross-Hatching:** A simple technique to find the last remaining cell in a row, column, or box.
-   **Naked Singles:** Finds cells where there is only one possible number.
-   **Hidden Singles:** Finds cells that are the only one in a row, column, or box that can contain a certain number.
-   **Locked Candidates:** Deals with candidates that are locked into a specific row or column within a box.
-   **Naked Tuples:** Finds sets of N cells in a row, column, or box that contain the same N candidates.
-   **Hidden Tuples:** Finds sets of N cells in a row, column, or box that are the only cells to contain a specific set of N candidates.
-   **Fish Techniques:** A generalization of techniques like X-Wing, Swordfish, and Jellyfish that identify and eliminate candidates based on patterns in rows and columns.
-   **Simple Coloring:** A technique that uses two colors to chain pairs of candidates.
-   **Backtracking:** A brute-force algorithm that tries to fill in numbers and backtracks when it hits a dead end. This is used to generate the initial board and as a solver of last resort.
-   **Exact Cover:** The solver can also frame the Sudoku puzzle as an exact cover problem and solve it using Donald Knuth's Algorithm X, implemented with Dancing Links (DLX). This technique is particularly effective for solving larger and more complex Sudoku variants.
-   **Cheat Solver:** This technique involves solving a copy of the puzzle using a brute-force method (like backtracking or exact cover) and then using the solution to remove incorrect pencil marks from the original puzzle.

## How to Build and Run

### Build

To build the solver, you can use a C++ compiler like g++.

```bash
g++ -std=c++17 -O3 src/*.cpp -o build/out
```

### Running the Solver

You can run the solver from the command line:

```bash
./build/out
```

This will generate a new puzzle, solve it, and write the steps to the `Steps/` directory as SVG files.

## Python Scripts

The `pysrc` directory contains Python scripts for interacting with the solver.

-   `run.py`: This script repeatedly runs the solver to find puzzles that require a specific solving technique. The script can be modified to check for different techniques.
-   `analyze.py`, `analyze2.py`, `collect.py`, `rate.py`: These scripts are used for analyzing the solver's performance and the difficulty of the generated puzzles.

## Future Work

-   **Jigsaw Sudoku:** Extend the solver to fully support Jigsaw Sudoku puzzles, building upon the existing `JigsawBoard` class.
