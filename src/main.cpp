#include <iostream>
#include <string>
#include <vector>
#include <cstring>
#include "sudoku.h"
#include "io.h"

int main(int argc, char* argv[]) {
    std::string input;
    std::string output;
    SudokuIO::Format format = SudokuIO::Format::Pretty;
    
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            SudokuIO::printUsage(argv[0]);
            return 0;
        } else if (strcmp(argv[i], "-o") == 0 || strcmp(argv[i], "--output") == 0) {
            if (i + 1 < argc) output = argv[++i];
        } else if (strcmp(argv[i], "-f") == 0 || strcmp(argv[i], "--format") == 0) {
            if (i + 1 < argc) format = SudokuIO::parseFormat(argv[++i]);
        } else {
            input = argv[i];
        }
    }
    
    if (input.empty()) {
        SudokuIO::printUsage(argv[0]);
        return 1;
    }
    
    auto puzzle = SudokuIO::loadPuzzle(input, format);
    if (!puzzle) {
        std::cerr << "Error: Could not load puzzle\n";
        return 1;
    }
    
    if (!puzzle->solve()) {
        std::cerr << "Error: Could not solve puzzle\n";
        return 1;
    }
    
    if (!SudokuIO::saveSolution(*puzzle, output, format)) {
        std::cerr << "Error: Could not save solution\n";
        return 1;
    }
    
    return 0;
}
