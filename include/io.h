#ifndef SUDOKU_IO_H
#define SUDOKU_IO_H

#include "sudoku.h"
#include <memory>
#include <string>
#include <memory>

class Sudoku;

class SudokuIO {
public:
    enum class Format {
        Text,
        Pretty,
        Json
    };

    static std::unique_ptr<Sudoku> loadPuzzle(const std::string& input, Format format = Format::Text);
    static bool saveSolution(const Sudoku& puzzle, const std::string& output, Format format = Format::Pretty);
    
    static void printUsage(const char* programName);
    static Format parseFormat(const std::string& fmt);
};

#endif
