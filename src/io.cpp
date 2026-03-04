#include "../include/io.h"
#include "../include/sudoku.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>

std::unique_ptr<Sudoku> SudokuIO::loadPuzzle(const std::string& input, Format format) {
    auto puzzle = std::make_unique<Sudoku>();
    
    if (format == Format::Text || format == Format::Pretty) {
        std::string content;
        std::ifstream file(input);
        if (file.is_open()) {
            std::stringstream buffer;
            buffer << file.rdbuf();
            content = buffer.str();
        } else {
            content = input;
        }
        
        content.erase(std::remove(content.begin(), content.end(), '\n'), content.end());
        content.erase(std::remove(content.begin(), content.end(), '\r'), content.end());
        content.erase(std::remove(content.begin(), content.end(), ' '), content.end());
        
        if (puzzle->loadFromString(content)) {
            return puzzle;
        }
    }
    
    return nullptr;
}

bool SudokuIO::saveSolution(const Sudoku& puzzle, const std::string& output, Format format) {
    if (output.empty() || output == "-") {
        if (format == Format::Json) {
            std::cout << "{\"solution\": \"" << puzzle.toString() << "\"}";
        } else if (format == Format::Pretty) {
            std::cout << puzzle.toPrettyString();
        } else {
            std::cout << puzzle.toString();
        }
        return true;
    }
    
    std::ofstream file(output);
    if (!file.is_open()) return false;
    
    if (format == Format::Json) {
        file << "{\"solution\": \"" << puzzle.toString() << "\"}\n";
    } else if (format == Format::Pretty) {
        file << puzzle.toPrettyString();
    } else {
        file << puzzle.toString() << "\n";
    }
    
    return true;
}

void SudokuIO::printUsage(const char* programName) {
    std::cout << "Usage: " << programName << " [options] [input]\n"
              << "Options:\n"
              << "  -o, --output FILE   Output file (default: stdout)\n"
              << "  -f, --format FORMAT Output format: text, pretty, json\n"
              << "  -h, --help          Show this help\n"
              << "\nInput can be a file or a puzzle string (81 chars)\n";
}

SudokuIO::Format SudokuIO::parseFormat(const std::string& fmt) {
    if (fmt == "pretty") return Format::Pretty;
    if (fmt == "json") return Format::Json;
    return Format::Text;
}
