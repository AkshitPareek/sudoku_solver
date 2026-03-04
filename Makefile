CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude -g
TARGET = sudoku_solver
TEST_TARGET = sudoku_tests

SOURCES = src/sudoku.cpp src/io.cpp src/main.cpp
TEST_SOURCES = tests/test_sudoku.cpp src/sudoku.cpp src/io.cpp

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

$(TEST_TARGET): $(TEST_SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TEST_TARGET) $(TEST_SOURCES) -lgtest -lgtest_main -pthread

test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET) puzzle.txt

.PHONY: all clean test
