CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Iinclude

SRC = src/minesweeper.cpp
TARGET = task

.PHONY: all run clean

all: $(TARGET)

$(TARGET): app/main.cpp $(SRC) include/minesweeper.h
	$(CXX) $(CXXFLAGS) app/main.cpp $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
