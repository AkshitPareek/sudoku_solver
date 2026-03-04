# Sudoku Solver

A fast C++17 Sudoku solver with constraint propagation and backtracking algorithms.

## Features

- **Multiple solving strategies**: Backtracking, constraint propagation, naked/hidden singles, pointing pairs, box-line reduction
- **Multiple input formats**: Text string (81 chars) or file input
- **Multiple output formats**: Plain text, pretty-printed grid, JSON
- **Command-line interface**: Flexible input/output options

## Building

```bash
make
```

## Running

```bash
# Solve from file
./sudoku_solver puzzle.txt

# Solve from stdin
echo "530070000600195000098000060800060003400803001700020006060000280000419005000080079" | ./sudoku_solver -

# Pretty output (default)
./sudoku_solver puzzle.txt

# JSON output
./sudoku_solver puzzle.txt -f json

# Save to file
./sudoku_solver puzzle.txt -o solution.txt

# Help
./sudoku_solver --help
```

## Input Format

81-character string where:
- `1-9` = filled cells
- `.` or `0` or `_` = empty cells

Example: `530070000600195000098000060800060003400803001700020006060000280000419005000080079`

## Testing

Requires Google Test. Build and run:

```bash
make test
```

**46 unit tests** covering:
- Edge cases: Empty puzzle, full puzzle, single empty cell
- Invalid inputs: Invalid characters, invalid length, duplicates
- Solving strategies: Naked singles, hidden singles, backtracking
- I/O module: File loading, saving, format parsing

## Project Structure

```
src/
  main.cpp       - Entry point
  sudoku.cpp     - Solver implementation
  io.cpp         - I/O handling
include/
  sudoku.h       - Solver header
  io.h           - I/O header
tests/
  test_sudoku.cpp - Unit tests
```

## Algorithm

The solver uses:
1. **Constraint propagation** - Reduces search space using naked/hidden singles
2. **Backtracking** - Explores possible solutions when propagation alone can't solve
3. **Advanced techniques** - Pointing pairs, box-line reduction for harder puzzles
