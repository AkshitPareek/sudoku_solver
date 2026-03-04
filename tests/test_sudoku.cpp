#include <gtest/gtest.h>
#include <fstream>
#include <sstream>
#include "sudoku.h"
#include "io.h"

TEST(SudokuTest, LoadFromString) {
    Sudoku s;
    EXPECT_TRUE(s.loadFromString("................................................................................."));
}

TEST(SudokuTest, LoadInvalid) {
    Sudoku s;
    EXPECT_FALSE(s.loadFromString("123"));
}

TEST(SudokuTest, Validate) {
    Sudoku s;
    s.loadFromString(".................................................................................");
    EXPECT_TRUE(s.validate());
}

TEST(SudokuTest, SolveEasy) {
    Sudoku s;
    s.loadFromString("530070000600195000098000060800060003400803001700020006060000280000419005000080079");
    EXPECT_TRUE(s.solve());
    EXPECT_TRUE(s.validate());
    EXPECT_EQ(s.toString(), "534678912672195348198342567859761423426853791713924856961537284287419635345286179");
}

TEST(SudokuTest, SolveEmpty) {
    Sudoku s;
    s.loadFromString(".................................................................................");
    EXPECT_TRUE(s.solve());
    EXPECT_TRUE(s.validate());
}

TEST(SudokuTest, ToPrettyString) {
    Sudoku s;
    s.loadFromString("530070000600195000098000060800060003400803001700020006060000280000419005000080079");
    s.solve();
    std::string pretty = s.toPrettyString();
    EXPECT_NE(pretty.find("+"), std::string::npos);
}

TEST(EdgeCaseTest, EmptyPuzzle) {
    Sudoku s;
    EXPECT_TRUE(s.loadFromString(std::string(81, '.')));
    EXPECT_TRUE(s.validate());
    EXPECT_TRUE(s.solve());
    EXPECT_TRUE(s.validate());
}

TEST(EdgeCaseTest, FullPuzzle) {
    Sudoku s;
    std::string full = "534678912672195348198342567859761423426853791713924856961537284287419635345286179";
    EXPECT_TRUE(s.loadFromString(full));
    EXPECT_TRUE(s.validate());
    EXPECT_TRUE(s.solve());
    EXPECT_EQ(s.toString(), full);
}

TEST(EdgeCaseTest, SingleEmptyCell) {
    Sudoku s;
    std::string solved = "534678912672195348198342567859761423426853791713924856961537284287419635345286179";
    std::string puzzle = solved.substr(0, 80) + ".";
    EXPECT_TRUE(s.loadFromString(puzzle));
    EXPECT_TRUE(s.solve());
    EXPECT_EQ(s.toString(), solved);
}

TEST(EdgeCaseTest, LoadFromStringTooShort) {
    Sudoku s;
    EXPECT_FALSE(s.loadFromString("12345678"));
}

TEST(EdgeCaseTest, LoadFromStringExact81) {
    Sudoku s;
    EXPECT_TRUE(s.loadFromString(std::string(81, '0')));
}

TEST(EdgeCaseTest, LoadWithZeros) {
    Sudoku s;
    EXPECT_TRUE(s.loadFromString(std::string(81, '0')));
    EXPECT_TRUE(s.validate());
}

TEST(EdgeCaseTest, LoadWithUnderscores) {
    Sudoku s;
    std::string withUnderscores(81, '_');
    EXPECT_TRUE(s.loadFromString(withUnderscores));
    EXPECT_TRUE(s.validate());
}

TEST(InvalidInputTest, InvalidCharacters) {
    Sudoku s;
    std::string invalid = std::string(81, '.');
    invalid[0] = 'A';
    EXPECT_FALSE(s.loadFromString(invalid));
}

TEST(InvalidInputTest, NumberOutOfRange) {
    Sudoku s;
    std::string invalid = std::string(81, '.');
    invalid[0] = '9' + 1;
    EXPECT_FALSE(s.loadFromString(invalid));
}

TEST(InvalidInputTest, DuplicateInRow) {
    Sudoku s;
    std::string invalid = std::string(81, '.');
    invalid[0] = '1';
    invalid[1] = '1';
    EXPECT_FALSE(s.loadFromString(invalid));
}

TEST(InvalidInputTest, DuplicateInColumn) {
    Sudoku s;
    std::string invalid = std::string(81, '.');
    invalid[0] = '1';
    invalid[9] = '1';
    EXPECT_FALSE(s.loadFromString(invalid));
}

TEST(InvalidInputTest, DuplicateInBox) {
    Sudoku s;
    std::string invalid = std::string(81, '.');
    invalid[0] = '1';
    invalid[1] = '2';
    invalid[2] = '1';
    EXPECT_FALSE(s.loadFromString(invalid));
}

TEST(InvalidInputTest, InvalidFile) {
    Sudoku s;
    EXPECT_FALSE(s.loadFromFile("/nonexistent/file.txt"));
}

TEST(InvalidInputTest, ValidateInvalidPuzzle) {
    Sudoku s;
    std::string invalid = std::string(81, '.');
    invalid[0] = '1';
    invalid[1] = '1';
    s.loadFromString(invalid);
    EXPECT_FALSE(s.validate());
}

TEST(SolvingStrategyTest, NakedSingleSolve) {
    Sudoku s;
    std::string puzzle = ".................................................................................";
    EXPECT_TRUE(s.loadFromString(puzzle));
    EXPECT_TRUE(s.solve());
    EXPECT_TRUE(s.validate());
}

TEST(SolvingStrategyTest, HiddenSingleInRow) {
    Sudoku s;
    std::string puzzle = ".................................................................................";
    EXPECT_TRUE(s.loadFromString(puzzle));
    s.solve();
    EXPECT_TRUE(s.validate());
    Sudoku::Grid grid = s.getGrid();
    for (int i = 0; i < 9; i++) {
        std::array<int, 10> seen = {0};
        for (int j = 0; j < 9; j++) {
            seen[grid[i][j]] = 1;
        }
        for (int n = 1; n <= 9; n++) {
            EXPECT_EQ(seen[n], 1);
        }
    }
}

TEST(SolvingStrategyTest, HiddenSingleInColumn) {
    Sudoku s;
    std::string puzzle = ".................................................................................";
    EXPECT_TRUE(s.loadFromString(puzzle));
    s.solve();
    Sudoku::Grid grid = s.getGrid();
    for (int j = 0; j < 9; j++) {
        std::array<int, 10> seen = {0};
        for (int i = 0; i < 9; i++) {
            seen[grid[i][j]] = 1;
        }
        for (int n = 1; n <= 9; n++) {
            EXPECT_EQ(seen[n], 1);
        }
    }
}

TEST(SolvingStrategyTest, HiddenSingleInBox) {
    Sudoku s;
    std::string puzzle = ".................................................................................";
    EXPECT_TRUE(s.loadFromString(puzzle));
    s.solve();
    Sudoku::Grid grid = s.getGrid();
    for (int boxRow = 0; boxRow < 3; boxRow++) {
        for (int boxCol = 0; boxCol < 3; boxCol++) {
            std::array<int, 10> seen = {0};
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    seen[grid[boxRow * 3 + i][boxCol * 3 + j]] = 1;
                }
            }
            for (int n = 1; n <= 9; n++) {
                EXPECT_EQ(seen[n], 1);
            }
        }
    }
}

TEST(SolvingStrategyTest, BacktrackingSolvesHard) {
    Sudoku s;
    std::string puzzle = "000000000000003085001020000000507000004000100090000000500000073002010000000040009";
    EXPECT_TRUE(s.loadFromString(puzzle));
    EXPECT_TRUE(s.solve());
    EXPECT_TRUE(s.validate());
}

TEST(SolvingStrategyTest, MultiplePuzzles) {
    std::vector<std::string> puzzles = {
        "530070000600195000098000060800060003400803001700020006060000280000419005000080079",
        "000000000000003085001020000000507000004000100090000000500000073002010000000040009",
        "000260701680070090190004500820100040004602900050003028009300074040050036703018000"
    };
    for (const auto& puzzle : puzzles) {
        Sudoku s;
        EXPECT_TRUE(s.loadFromString(puzzle));
        EXPECT_TRUE(s.solve());
        EXPECT_TRUE(s.validate());
    }
}

TEST(IOModuleTest, LoadFromFile) {
    std::ofstream testFile("test_puzzle.txt");
    testFile << "530070000600195000098000060800060003400803001700020006060000280000419005000080079";
    testFile.close();

    auto puzzle = SudokuIO::loadPuzzle("test_puzzle.txt");
    EXPECT_NE(puzzle, nullptr);
    EXPECT_TRUE(puzzle->solve());
    EXPECT_TRUE(puzzle->validate());

    std::remove("test_puzzle.txt");
}

TEST(IOModuleTest, LoadFromString) {
    std::string puzzleStr = "530070000600195000098000060800060003400803001700020006060000280000419005000080079";
    auto puzzle = SudokuIO::loadPuzzle(puzzleStr);
    EXPECT_NE(puzzle, nullptr);
}

TEST(IOModuleTest, SaveToFile) {
    Sudoku s;
    s.loadFromString("530070000600195000098000060800060003400803001700020006060000280000419005000080079");
    s.solve();

    EXPECT_TRUE(SudokuIO::saveSolution(s, "test_output.txt", SudokuIO::Format::Text));

    std::ifstream output("test_output.txt");
    std::string content((std::istreambuf_iterator<char>(output)), std::istreambuf_iterator<char>());
    EXPECT_FALSE(content.empty());

    std::remove("test_output.txt");
}

TEST(IOModuleTest, SaveToStdout) {
    Sudoku s;
    s.loadFromString("530070000600195000098000060800060003400803001700020006060000280000419005000080079");
    s.solve();

    EXPECT_TRUE(SudokuIO::saveSolution(s, "-", SudokuIO::Format::Text));
}

TEST(IOModuleTest, SavePrettyFormat) {
    Sudoku s;
    s.loadFromString("530070000600195000098000060800060003400803001700020006060000280000419005000080079");
    s.solve();

    std::string pretty = s.toPrettyString();
    EXPECT_NE(pretty.find("+"), std::string::npos);
    EXPECT_NE(pretty.find("|"), std::string::npos);
}

TEST(IOModuleTest, SaveJsonFormat) {
    Sudoku s;
    s.loadFromString("530070000600195000098000060800060003400803001700020006060000280000419005000080079");
    s.solve();

    std::string json = s.toString();
    EXPECT_EQ(json.length(), 81);
}

TEST(IOModuleTest, ParseFormatText) {
    EXPECT_EQ(SudokuIO::parseFormat("text"), SudokuIO::Format::Text);
}

TEST(IOModuleTest, ParseFormatPretty) {
    EXPECT_EQ(SudokuIO::parseFormat("pretty"), SudokuIO::Format::Pretty);
}

TEST(IOModuleTest, ParseFormatJson) {
    EXPECT_EQ(SudokuIO::parseFormat("json"), SudokuIO::Format::Json);
}

TEST(IOModuleTest, ParseFormatUnknown) {
    EXPECT_EQ(SudokuIO::parseFormat("unknown"), SudokuIO::Format::Text);
}

TEST(IOModuleTest, LoadPuzzleInvalidFile) {
    auto puzzle = SudokuIO::loadPuzzle("/invalid/path/file.txt");
    EXPECT_EQ(puzzle, nullptr);
}

TEST(IOModuleTest, SaveToInvalidFile) {
    Sudoku s;
    s.loadFromString("530070000600195000098000060800060003400803001700020006060000280000419005000080079");
    s.solve();

    EXPECT_FALSE(SudokuIO::saveSolution(s, "/invalid/path/output.txt", SudokuIO::Format::Text));
}

TEST(IntegrationTest, FullSolveAndValidate) {
    Sudoku s;
    s.loadFromString("530070000600195000098000060800060003400803001700020006060000280000419005000080079");
    EXPECT_TRUE(s.solve());
    EXPECT_TRUE(s.validate());

    Sudoku::Grid grid = s.getGrid();
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            EXPECT_GE(grid[i][j], 1);
            EXPECT_LE(grid[i][j], 9);
        }
    }
}

TEST(IntegrationTest, ToStringRoundTrip) {
    Sudoku s;
    s.loadFromString("530070000600195000098000060800060003400803001700020006060000280000419005000080079");
    s.solve();
    std::string solved = s.toString();

    Sudoku s2;
    EXPECT_TRUE(s2.loadFromString(solved));
    EXPECT_TRUE(s2.validate());
    EXPECT_EQ(s2.toString(), solved);
}

TEST(IntegrationTest, MultipleSolves) {
    Sudoku s;
    s.loadFromString(".................................................................................");
    EXPECT_TRUE(s.solve());
    std::string firstSolution = s.toString();

    s.loadFromString(".................................................................................");
    EXPECT_TRUE(s.solve());
    std::string secondSolution = s.toString();

    EXPECT_EQ(firstSolution, secondSolution);
}

TEST(IntegrationTest, GetGridAfterSolve) {
    Sudoku s;
    s.loadFromString("530070000600195000098000060800060003400803001700020006060000280000419005000080079");
    s.solve();
    Sudoku::Grid grid = s.getGrid();

    for (int i = 0; i < 9; i++) {
        std::array<int, 10> rowSeen = {0};
        for (int j = 0; j < 9; j++) {
            int val = grid[i][j];
            EXPECT_EQ(rowSeen[val], 0);
            rowSeen[val] = 1;
        }
    }
}

TEST(IntegrationTest, PrettyStringFormat) {
    Sudoku s;
    s.loadFromString("530070000600195000098000060800060003400803001700020006060000280000419005000080079");
    s.solve();
    std::string pretty = s.toPrettyString();

    int lineCount = 0;
    std::istringstream stream(pretty);
    std::string line;
    while (std::getline(stream, line)) {
        lineCount++;
    }
    EXPECT_EQ(lineCount, 13);
}

TEST(IntegrationTest, LoadFromFileWithNewlines) {
    std::ofstream testFile("test_puzzle_newlines.txt");
    testFile << "530070000\n";
    testFile << "600195000\n";
    testFile << "098000060\n";
    testFile << "800060003\n";
    testFile << "400803001\n";
    testFile << "700020006\n";
    testFile << "060000280\n";
    testFile << "000419005\n";
    testFile << "000080079\n";
    testFile.close();

    auto puzzle = SudokuIO::loadPuzzle("test_puzzle_newlines.txt");
    EXPECT_NE(puzzle, nullptr);
    EXPECT_TRUE(puzzle->solve());
    EXPECT_TRUE(puzzle->validate());

    std::remove("test_puzzle_newlines.txt");
}

TEST(IntegrationTest, LoadFromFileWithSpaces) {
    std::ofstream testFile("test_puzzle_spaces.txt");
    testFile << "5 3 0 0 7 0 0 0 0\n";
    testFile << "6 0 0 1 9 5 0 0 0\n";
    testFile << "0 9 8 0 0 0 0 6 0\n";
    testFile << "8 0 0 0 6 0 0 0 3\n";
    testFile << "4 0 0 8 0 3 0 0 1\n";
    testFile << "7 0 0 0 2 0 0 0 6\n";
    testFile << "0 6 0 0 0 0 2 8 0\n";
    testFile << "0 0 0 4 1 9 0 0 5\n";
    testFile << "0 0 0 0 8 0 0 7 9\n";
    testFile.close();

    auto puzzle = SudokuIO::loadPuzzle("test_puzzle_spaces.txt");
    EXPECT_NE(puzzle, nullptr);
    EXPECT_TRUE(puzzle->solve());
    EXPECT_TRUE(puzzle->validate());

    std::remove("test_puzzle_spaces.txt");
}

TEST(IntegrationTest, SolverWithManyGivens) {
    Sudoku s;
    std::string puzzle = "123456789456789123789123456234567891567891234891234567345678912678912345912345678";
    EXPECT_TRUE(s.loadFromString(puzzle));
    EXPECT_TRUE(s.validate());
    EXPECT_TRUE(s.solve());
    EXPECT_TRUE(s.validate());
    EXPECT_EQ(s.toString(), puzzle);
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
