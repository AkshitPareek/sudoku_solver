#ifndef SUDOKU_H
#define SUDOKU_H

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

class Sudoku {
public:
    using Grid = std::array<std::array<int, 9>, 9>;
    using Candidates = std::array<std::array<std::vector<int>, 9>, 9>;

    Sudoku();
    explicit Sudoku(const Grid& grid);

    bool loadFromString(const std::string& str);
    bool loadFromFile(const std::string& filename);
    
    bool solve();
    bool validate() const;
    
    Grid getGrid() const;
    std::string toString() const;
    std::string toPrettyString() const;

private:
    Grid grid_;
    Candidates candidates_;
    bool solved_;

    void initializeCandidates();
    void updateCandidates(int row, int col);
    bool findEmptyCell(int& row, int& col) const;
    bool isValid(int row, int col, int num) const;
    
    bool nakedSingles();
    bool hiddenSingles();
    bool pointingPairs();
    bool boxLineReduction();
    
    bool constraintPropagation();
    bool backtrackSolve();
};

#endif
