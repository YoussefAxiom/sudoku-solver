# Sudoku Solver

A console program in C++ that reads a 9x9 Sudoku puzzle, solves it with backtracking recursion, and checks the result.

## What it does

- Reads 9 rows of 9 characters. `1`-`9` are clues, `0` or `.` is an empty cell, and spaces between the digits are allowed.
- Checks the input first: a row of the wrong length, a character that is not a digit or `.`, or a puzzle that already repeats a number in a row, column or box is rejected with a message.
- Solves the puzzle with backtracking: it finds the first empty cell, tries 1-9, goes deeper, and undoes the guess when a branch fails.
- Prints the solution, the number of guesses it tried, and then verifies the result: every cell is filled, every row, column and 3x3 box has 1-9 exactly once, and every original clue is unchanged.
- Prints "No solution exists" when the puzzle cannot be solved.

## How to build and run

You need a C++ compiler. With g++:

```bash
g++ -std=c++17 main.cpp -o sudoku
./sudoku
```

Paste a puzzle, for example:

```
530070000
600195000
098000060
800060003
400803001
700020006
060000280
000419005
000080079
```

## What I learned

- Recursion with backtracking: make a guess, recurse, and undo it (`grid[row][col] = 0`) when the branch fails.
- Using a helper (`findEmpty`) to pick the next cell, and a check (`isSafe`) for the row, the column and the 3x3 box.
- Validating the input before solving, so a broken puzzle gets a clear message instead of a wrong answer.
- Verifying the answer instead of trusting it: the program re-checks the finished grid and the original clues.

## Interview question

**Why does backtracking work for Sudoku, and what is the worst case?**

Because the puzzle has a finite search tree and every guess is checkable immediately against its row, column and box: when a guess makes the grid invalid, that whole branch is dead and can be abandoned. The worst case is exponential in the number of empty cells, which is why the constraint check prunes early, and why the program reports how many guesses it tried.

