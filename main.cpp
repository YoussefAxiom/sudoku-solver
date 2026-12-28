// Sudoku Solver
// Reads a 9x9 puzzle from the user, solves it with backtracking recursion,
// and checks that the result is a valid solution.

#include <iostream>
#include <string>

using namespace std;

const int SIZE = 9;

void printGrid(const int grid[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; ++row) {
        if (row % 3 == 0 && row != 0) {
            cout << "------+-------+------\n";
        }
        for (int col = 0; col < SIZE; ++col) {
            if (col % 3 == 0 && col != 0) {
                cout << "| ";
            }
            if (grid[row][col] == 0) {
                cout << ". ";
            } else {
                cout << grid[row][col] << ' ';
            }
        }
        cout << "\n";
    }
}

// True when value can go in this cell without breaking a row, a column or a box.
bool isSafe(const int grid[SIZE][SIZE], int row, int col, int value) {
    for (int i = 0; i < SIZE; ++i) {
        if (grid[row][i] == value) {
            return false;
        }
        if (grid[i][col] == value) {
            return false;
        }
    }

    int boxRow = (row / 3) * 3;
    int boxCol = (col / 3) * 3;
    for (int r = boxRow; r < boxRow + 3; ++r) {
        for (int c = boxCol; c < boxCol + 3; ++c) {
            if (grid[r][c] == value) {
                return false;
            }
        }
    }
    return true;
}

// Finds the first empty cell. Returns false when the grid is full.
bool findEmpty(const int grid[SIZE][SIZE], int &row, int &col) {
    for (row = 0; row < SIZE; ++row) {
        for (col = 0; col < SIZE; ++col) {
            if (grid[row][col] == 0) {
                return true;
            }
        }
    }
    return false;
}

// Backtracking: try 1-9 in the first empty cell, go deeper,
// and undo the guess when the branch fails.
bool solve(int grid[SIZE][SIZE], long long &steps) {
    int row = 0;
    int col = 0;
    if (!findEmpty(grid, row, col)) {
        return true; // no empty cell left
    }

    for (int value = 1; value <= SIZE; ++value) {
        ++steps;
        if (isSafe(grid, row, col, value)) {
            grid[row][col] = value;
            if (solve(grid, steps)) {
                return true;
            }
            grid[row][col] = 0; // backtrack
        }
    }
    return false;
}

// True when the puzzle has no repeated clue in a row, a column or a box.
bool isValidPuzzle(int grid[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; ++row) {
        for (int col = 0; col < SIZE; ++col) {
            int value = grid[row][col];
            if (value == 0) {
                continue;
            }
            grid[row][col] = 0; // ignore the cell itself while checking
            bool safe = isSafe(grid, row, col, value);
            grid[row][col] = value;
            if (!safe) {
                return false;
            }
        }
    }
    return true;
}

// True when every cell is filled and every row, column and box has 1-9 once.
bool isSolved(const int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        bool rowSeen[SIZE + 1] = {false};
        bool colSeen[SIZE + 1] = {false};
        for (int j = 0; j < SIZE; ++j) {
            int rowValue = grid[i][j];
            int colValue = grid[j][i];
            if (rowValue < 1 || rowValue > SIZE || colValue < 1 || colValue > SIZE) {
                return false;
            }
            if (rowSeen[rowValue] || colSeen[colValue]) {
                return false;
            }
            rowSeen[rowValue] = true;
            colSeen[colValue] = true;
        }
    }

    for (int boxRow = 0; boxRow < SIZE; boxRow += 3) {
        for (int boxCol = 0; boxCol < SIZE; boxCol += 3) {
            bool seen[SIZE + 1] = {false};
            for (int r = boxRow; r < boxRow + 3; ++r) {
                for (int c = boxCol; c < boxCol + 3; ++c) {
                    int value = grid[r][c];
                    if (value < 1 || value > SIZE || seen[value]) {
                        return false;
                    }
                    seen[value] = true;
                }
            }
        }
    }
    return true;
}

// Reads nine rows of nine characters. 0 or . means an empty cell.
bool readPuzzle(int grid[SIZE][SIZE]) {
    cout << "Enter 9 rows. Use 1-9 for clues and 0 or . for an empty cell.\n";
    cout << "(Spaces between the digits are allowed.)\n\n";

    for (int row = 0; row < SIZE; ++row) {
        cout << "  Row " << (row + 1) << ": ";
        string line;
        if (!getline(cin, line)) {
            return false;
        }

        string cleaned;
        for (char c : line) {
            if (c != ' ' && c != '\t') {
                cleaned += c;
            }
        }
        if (cleaned.size() != static_cast<size_t>(SIZE)) {
            cout << "  A row must have exactly 9 characters.\n";
            return false;
        }

        for (int col = 0; col < SIZE; ++col) {
            char c = cleaned[col];
            if (c == '.' || c == '0') {
                grid[row][col] = 0;
            } else if (c >= '1' && c <= '9') {
                grid[row][col] = c - '0';
            } else {
                cout << "  Invalid character '" << c << "'.\n";
                return false;
            }
        }
    }
    return true;
}

int main() {
    cout << "Sudoku Solver\n";
    cout << "=============\n\n";

    int grid[SIZE][SIZE];
    for (int row = 0; row < SIZE; ++row) {
        for (int col = 0; col < SIZE; ++col) {
            grid[row][col] = 0;
        }
    }

    if (!readPuzzle(grid)) {
        cout << "No puzzle to solve.\n";
        return 1;
    }

    cout << "\nPuzzle:\n";
    printGrid(grid);

    if (!isValidPuzzle(grid)) {
        cout << "\nThis puzzle already breaks the Sudoku rules "
             << "(a number is repeated in a row, a column or a box).\n";
        return 1;
    }

    // Work on a copy so the puzzle stays visible for comparison.
    int working[SIZE][SIZE];
    for (int row = 0; row < SIZE; ++row) {
        for (int col = 0; col < SIZE; ++col) {
            working[row][col] = grid[row][col];
        }
    }

    long long steps = 0;
    if (!solve(working, steps)) {
        cout << "\nNo solution exists for this puzzle.\n";
        return 1;
    }

    cout << "\nSolution (" << steps << " guesses tried):\n";
    printGrid(working);

    // Check the clues were kept and the grid really is a valid solution.
    bool cluesKept = true;
    for (int row = 0; row < SIZE; ++row) {
        for (int col = 0; col < SIZE; ++col) {
            if (grid[row][col] != 0 && grid[row][col] != working[row][col]) {
                cluesKept = false;
            }
        }
    }

    if (cluesKept && isSolved(working)) {
        cout << "\nCheck: the solution is valid and every clue is unchanged.\n";
    } else {
        cout << "\nCheck failed: the solution is not valid.\n";
        return 1;
    }

    return 0;
}
