CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude -I/tmp/gtest_install/include -g
GTEST_LIBS = -L/tmp/gtest_install/lib -lgtest -lgtest_main -pthread
TARGET = sudoku_solver
TEST_TARGET = sudoku_tests

SOURCES = src/sudoku.cpp src/io.cpp src/main.cpp
TEST_SOURCES = tests/test_sudoku.cpp src/sudoku.cpp src/io.cpp

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

$(TEST_TARGET): $(TEST_SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TEST_TARGET) $(TEST_SOURCES) $(GTEST_LIBS)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET) puzzle.txt

.PHONY: all clean test
