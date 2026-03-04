#include <gtest/gtest.h>
#include "sudoku.h"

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

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
