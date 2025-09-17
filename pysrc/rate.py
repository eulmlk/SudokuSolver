import sys
import math
import copy


def get_candidates(grid, row, col):
    if grid[row][col] != 0:
        return []
    used = set(grid[row])
    used.update(grid[r][col] for r in range(9))
    br, bc = 3 * (row // 3), 3 * (col // 3)
    for r in range(br, br + 3):
        for c in range(bc, bc + 3):
            used.add(grid[r][c])
    return [n for n in range(1, 10) if n not in used]


def solve_with_entropy(puzzle):
    empties = [(r, c) for r in range(9) for c in range(9) if puzzle[r][c] == 0]
    if not empties:
        return True, 0.0

    cand_list = []
    for r, c in empties:
        options = get_candidates(puzzle, r, c)
        if not options:
            return False, None
        cand_list.append((r, c, options))

    r, c, options = min(cand_list, key=lambda x: len(x[2]))
    n = len(options)
    entropy_step = math.log2(n)

    for candidate in options:
        new_puzzle = copy.deepcopy(puzzle)
        new_puzzle[r][c] = candidate
        solved, sub_entropy = solve_with_entropy(new_puzzle)
        if solved:
            return True, entropy_step + sub_entropy

    return False, None


def compute_entropy_and_difficulty(grid):
    solved, d = solve_with_entropy(grid)
    if not solved:
        raise ValueError("Puzzle is unsolvable or invalid.")
    if d < 1:
        D = "Easy"
    elif d < 2:
        D = "Medium"
    elif d < 3:
        D = "Hard"
    else:
        D = "Very Hard"
    return d, D


def read_sudoku_from_file(filename):
    with open(filename, "rb") as f:
        data = f.read()

    if len(data) < 2:
        raise ValueError("Invalid file format.")

    n = data[0]
    board_type = data[1]  # not used, but read for consistency

    if len(data) != n * n + 2:
        raise ValueError("Invalid file size for the board dimensions.")

    board = []
    idx = 2
    for i in range(n):
        row = []
        for j in range(n):
            row.append(data[idx])
            idx += 1
        board.append(row)

    return board


def print_board(board):
    for row in board:
        print(" ".join(str(x) for x in row))


def main():
    if len(sys.argv) != 2:
        print("Usage: python3 script.py <binary_file>")
        sys.exit(1)

    filename = sys.argv[1]
    board = read_sudoku_from_file(filename)

    print("Read Sudoku Board:")
    print_board(board)

    d_value, difficulty_level = compute_entropy_and_difficulty(board)

    print(f"\nTotal entropy (d): {d_value:.4f}")
    print(f"Predicted difficulty level: {difficulty_level}")


if __name__ == "__main__":
    main()
