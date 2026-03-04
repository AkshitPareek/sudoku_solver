#include "../include/sudoku.h"
#include <algorithm>
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>

Sudoku::Sudoku() : solved_(false) {
    grid_.fill(std::array<int, 9>{});
    grid_.fill({0, 0, 0, 0, 0, 0, 0, 0, 0});
    initializeCandidates();
}

Sudoku::Sudoku(const Grid& grid) : grid_(grid), solved_(false) {
    initializeCandidates();
}

void Sudoku::initializeCandidates() {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            candidates_[i][j].clear();
            if (grid_[i][j] == 0) {
                for (int n = 1; n <= 9; n++) {
                    if (isValid(i, j, n)) {
                        candidates_[i][j].push_back(n);
                    }
                }
            }
        }
    }
}

bool Sudoku::loadFromString(const std::string& str) {
    if (str.length() < 81) return false;
    
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            char c = str[i * 9 + j];
            if (c >= '1' && c <= '9') {
                grid_[i][j] = c - '0';
            } else if (c == '.' || c == '0' || c == '_') {
                grid_[i][j] = 0;
            } else {
                return false;
            }
        }
    }
    
    if (!validate()) return false;
    initializeCandidates();
    solved_ = false;
    return true;
}

bool Sudoku::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    return loadFromString(buffer.str());
}

bool Sudoku::solve() {
    if (!validate()) return false;
    
    if (constraintPropagation()) {
        return solved_ = backtrackSolve();
    }
    return solved_ = backtrackSolve();
}

bool Sudoku::backtrackSolve() {
    int row, col;
    if (!findEmptyCell(row, col)) {
        return true;
    }

    for (int num : candidates_[row][col]) {
        if (isValid(row, col, num)) {
            grid_[row][col] = num;
            auto oldCandidates = candidates_;
            
            updateCandidates(row, col);
            
            if (backtrackSolve()) {
                return true;
            }
            
            grid_[row][col] = 0;
            candidates_ = oldCandidates;
        }
    }
    return false;
}

bool Sudoku::constraintPropagation() {
    bool changed = true;
    while (changed) {
        changed = false;
        if (nakedSingles()) changed = true;
        if (solved_) return true;
        if (hiddenSingles()) changed = true;
        if (pointingPairs()) changed = true;
        if (boxLineReduction()) changed = true;
    }
    return true;
}

bool Sudoku::nakedSingles() {
    bool changed = false;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (grid_[i][j] == 0 && candidates_[i][j].size() == 1) {
                grid_[i][j] = candidates_[i][j][0];
                updateCandidates(i, j);
                changed = true;
            }
        }
    }
    return changed;
}

bool Sudoku::hiddenSingles() {
    bool changed = false;
    
    for (int i = 0; i < 9; i++) {
        std::vector<int> count(10, 0);
        for (int j = 0; j < 9; j++) {
            for (int num : candidates_[i][j]) count[num]++;
        }
        for (int num = 1; num <= 9; num++) {
            if (count[num] == 1) {
                for (int j = 0; j < 9; j++) {
                    if (grid_[i][j] == 0) {
                        auto it = std::find(candidates_[i][j].begin(), candidates_[i][j].end(), num);
                        if (it != candidates_[i][j].end()) {
                            grid_[i][j] = num;
                            updateCandidates(i, j);
                            changed = true;
                        }
                    }
                }
            }
        }
    }
    
    for (int j = 0; j < 9; j++) {
        std::vector<int> count(10, 0);
        for (int i = 0; i < 9; i++) {
            for (int num : candidates_[i][j]) count[num]++;
        }
        for (int num = 1; num <= 9; num++) {
            if (count[num] == 1) {
                for (int i = 0; i < 9; i++) {
                    if (grid_[i][j] == 0) {
                        auto it = std::find(candidates_[i][j].begin(), candidates_[i][j].end(), num);
                        if (it != candidates_[i][j].end()) {
                            grid_[i][j] = num;
                            updateCandidates(i, j);
                            changed = true;
                        }
                    }
                }
            }
        }
    }
    
    return changed;
}

bool Sudoku::pointingPairs() {
    bool changed = false;
    
    for (int boxRow = 0; boxRow < 3; boxRow++) {
        for (int boxCol = 0; boxCol < 3; boxCol++) {
            for (int num = 1; num <= 9; num++) {
                std::vector<std::pair<int, int>> positions;
                for (int i = 0; i < 3; i++) {
                    for (int j = 0; j < 3; j++) {
                        int r = boxRow * 3 + i;
                        int c = boxCol * 3 + j;
                        if (grid_[r][c] == 0) {
                            auto it = std::find(candidates_[r][c].begin(), candidates_[r][c].end(), num);
                            if (it != candidates_[r][c].end()) {
                                positions.push_back({r, c});
                            }
                        }
                    }
                }
                
                if (positions.size() >= 2 && positions.size() <= 3) {
                    bool sameRow = true, sameCol = true;
                    for (auto& p : positions) {
                        if (p.first != positions[0].first) sameRow = false;
                        if (p.second != positions[0].second) sameCol = false;
                    }
                    
                    if (sameRow) {
                        int row = positions[0].first;
                        for (int c = 0; c < 9; c++) {
                            if (c / 3 != boxCol) {
                                auto& cand = candidates_[row][c];
                                auto it = std::find(cand.begin(), cand.end(), num);
                                if (it != cand.end()) {
                                    cand.erase(it);
                                    changed = true;
                                }
                            }
                        }
                    }
                    
                    if (sameCol) {
                        int col = positions[0].second;
                        for (int r = 0; r < 9; r++) {
                            if (r / 3 != boxRow) {
                                auto& cand = candidates_[r][col];
                                auto it = std::find(cand.begin(), cand.end(), num);
                                if (it != cand.end()) {
                                    cand.erase(it);
                                    changed = true;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    
    return changed;
}

bool Sudoku::boxLineReduction() {
    bool changed = false;
    
    for (int row = 0; row < 9; row++) {
        for (int num = 1; num <= 9; num++) {
            std::vector<int> cols;
            for (int c = 0; c < 9; c++) {
                if (grid_[row][c] == 0) {
                    auto it = std::find(candidates_[row][c].begin(), candidates_[row][c].end(), num);
                    if (it != candidates_[row][c].end()) {
                        cols.push_back(c);
                    }
                }
            }
            
            if (cols.size() >= 2 && cols.size() <= 3) {
                bool sameBox = true;
                for (int c : cols) {
                    if (c / 3 != cols[0] / 3) sameBox = false;
                }
                
                if (sameBox) {
                    int boxCol = cols[0] / 3;
                    int boxRow = row / 3;
                    for (int r = boxRow * 3; r < boxRow * 3 + 3; r++) {
                        if (r != row) {
                            auto& cand = candidates_[r][boxCol * 3 + 0];
                            for (int k = 1; k < 3; k++) {
                                auto& cand2 = candidates_[r][boxCol * 3 + k];
                                auto it = std::find(cand2.begin(), cand2.end(), num);
                                if (it != cand2.end()) {
                                    cand2.erase(it);
                                    changed = true;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    
    return changed;
}

void Sudoku::updateCandidates(int row, int col) {
    int num = grid_[row][col];
    if (num == 0) return;
    
    for (int c = 0; c < 9; c++) {
        auto& cand = candidates_[row][c];
        cand.erase(std::remove(cand.begin(), cand.end(), num), cand.end());
    }
    
    for (int r = 0; r < 9; r++) {
        auto& cand = candidates_[r][col];
        cand.erase(std::remove(cand.begin(), cand.end(), num), cand.end());
    }
    
    int boxRow = (row / 3) * 3;
    int boxCol = (col / 3) * 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            auto& cand = candidates_[boxRow + i][boxCol + j];
            cand.erase(std::remove(cand.begin(), cand.end(), num), cand.end());
        }
    }
}

bool Sudoku::findEmptyCell(int& row, int& col) const {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (grid_[i][j] == 0) {
                row = i;
                col = j;
                return true;
            }
        }
    }
    return false;
}

bool Sudoku::isValid(int row, int col, int num) const {
    for (int c = 0; c < 9; c++) {
        if (grid_[row][c] == num) return false;
    }
    
    for (int r = 0; r < 9; r++) {
        if (grid_[r][col] == num) return false;
    }
    
    int boxRow = (row / 3) * 3;
    int boxCol = (col / 3) * 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid_[boxRow + i][boxCol + j] == num) return false;
        }
    }
    
    return true;
}

bool Sudoku::validate() const {
    for (int i = 0; i < 9; i++) {
        std::array<bool, 10> seen = {false};
        for (int j = 0; j < 9; j++) {
            int num = grid_[i][j];
            if (num != 0) {
                if (seen[num]) return false;
                seen[num] = true;
            }
        }
    }
    
    for (int j = 0; j < 9; j++) {
        std::array<bool, 10> seen = {false};
        for (int i = 0; i < 9; i++) {
            int num = grid_[i][j];
            if (num != 0) {
                if (seen[num]) return false;
                seen[num] = true;
            }
        }
    }
    
    for (int boxRow = 0; boxRow < 3; boxRow++) {
        for (int boxCol = 0; boxCol < 3; boxCol++) {
            std::array<bool, 10> seen = {false};
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    int num = grid_[boxRow * 3 + i][boxCol * 3 + j];
                    if (num != 0) {
                        if (seen[num]) return false;
                        seen[num] = true;
                    }
                }
            }
        }
    }
    
    return true;
}

Sudoku::Grid Sudoku::getGrid() const {
    return grid_;
}

std::string Sudoku::toString() const {
    std::string result;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            result += (grid_[i][j] == 0) ? std::string(".") : std::to_string(grid_[i][j]);
        }
    }
    return result;
}

std::string Sudoku::toPrettyString() const {
    std::string result;
    result += "+-------+-------+-------+\n";
    for (int i = 0; i < 9; i++) {
        result += "| ";
        for (int j = 0; j < 9; j++) {
            result += (grid_[i][j] == 0) ? ". " : std::to_string(grid_[i][j]) + " ";
            if ((j + 1) % 3 == 0) result += "| ";
        }
        result += "\n";
        if ((i + 1) % 3 == 0) result += "+-------+-------+-------+\n";
    }
    return result;
}
