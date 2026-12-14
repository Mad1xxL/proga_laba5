#include "minesweeper.h"

#include <algorithm>
#include <iostream>
#include <queue>
#include <stdexcept>

ClosedCell::ClosedCell(bool mine) : mine_(mine) {}

char ClosedCell::symbol() const {
    return flagged_ ? 'F' : '#';
}

bool ClosedCell::isOpen() const {
    return false;
}

bool ClosedCell::isMine() const {
    return mine_;
}

void ClosedCell::open() {
}

void ClosedCell::toggleFlag() {
    flagged_ = !flagged_;
}

OpenCell::OpenCell(int minesAround, bool mine) : minesAround_(minesAround), mine_(mine) {}

char OpenCell::symbol() const {
    if (mine_) {
        return '*';
    }
    return minesAround_ == 0 ? '.' : static_cast<char>('0' + minesAround_);
}

bool OpenCell::isOpen() const {
    return true;
}

bool OpenCell::isMine() const {
    return mine_;
}

void OpenCell::open() {}
void OpenCell::toggleFlag() {}

Minesweeper::Minesweeper(int rows, int columns, int mines, unsigned seed) {
    if (rows <= 0 || columns <= 0 || mines < 0 || mines >= rows * columns) {
        throw std::invalid_argument("Некорректный размер поля или число мин");
    }

    rows_ = rows;
    columns_ = columns;
    mines_ = mines;
    seed_ = seed;

    mineMap_.resize(static_cast<std::size_t>(rows * columns), false);
    cells_.resize(static_cast<std::size_t>(rows * columns), nullptr);

    for (int row = 0; row < rows_; row++) {
        for (int column = 0; column < columns_; column++) {
            int cellIndex = index(row, column);
            cells_[cellIndex] = new ClosedCell(false);
        }
    }
}

Minesweeper::~Minesweeper() {
    for (Cell* cell : cells_) {
        delete cell;
    }
}

void Minesweeper::generate(unsigned seed, int safeRow, int safeColumn) {
    std::vector<int> positions(rows_ * columns_);
    int positionCount = 0;

    for (int row = 0; row < rows_; row++) {
        for (int column = 0; column < columns_; column++) {
            if (row == safeRow && column == safeColumn) {
                continue;
            }

            positions[positionCount] = index(row, column);
            positionCount++;
        }
    }

    std::mt19937 generator(seed);
    std::shuffle(positions.begin(), positions.begin() + positionCount, generator);

    for (int i = 0; i < rows_ * columns_; i++) {
        mineMap_[i] = false;
    }

    for (int i = 0; i < mines_; i++) {
        int position = positions[i];
        mineMap_[position] = true;
    }

    for (int row = 0; row < rows_; row++) {
        for (int column = 0; column < columns_; column++) {
            int cellIndex = index(row, column);
            bool hasMine = mineMap_[cellIndex];

            delete cells_[cellIndex];
            cells_[cellIndex] = new ClosedCell(hasMine);
        }
    }
}

int Minesweeper::index(int row, int column) const {
    return row * columns_ + column;
}

bool Minesweeper::valid(int row, int column) const {
    return row >= 0 && row < rows_ && column >= 0 && column < columns_;
}

int Minesweeper::countMinesAround(int row, int column) const {
    int count = 0;
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            bool currentCell = dr == 0 && dc == 0;
            if (currentCell) {
                continue;
            }

            int neighborRow = row + dr;
            int neighborColumn = column + dc;
            if (!valid(neighborRow, neighborColumn)) {
                continue;
            }

            int neighborIndex = index(neighborRow, neighborColumn);
            bool neighborHasMine = mineMap_[neighborIndex];
            if (neighborHasMine) {
                count++;
            }
        }
    }
    return count;
}

bool Minesweeper::open(int row, int column) {
    if (!valid(row, column) || lost_ || won()) {
        return false;
    }
    if (!generated_) {
        generate(seed_, row, column);
        generated_ = true;
    }

    const int position = index(row, column);
    if (cells_[static_cast<std::size_t>(position)]->isOpen()) {
        return true;
    }
    if (cells_[static_cast<std::size_t>(position)]->isMine()) {
        delete cells_[static_cast<std::size_t>(position)];
        cells_[static_cast<std::size_t>(position)] = new OpenCell(0, true);
        lost_ = true;
        return false;
    }
    revealEmptyArea(row, column);
    return true;
}

void Minesweeper::revealEmptyArea(int row, int column) {
    std::queue<std::pair<int, int>> queue;
    queue.push({row, column});
    while (!queue.empty()) {
        const auto [currentRow, currentColumn] = queue.front();
        queue.pop();
        if (!valid(currentRow, currentColumn)) {
            continue;
        }
        const int position = index(currentRow, currentColumn);
        if (cells_[static_cast<std::size_t>(position)]->isOpen() ||
            cells_[static_cast<std::size_t>(position)]->isMine()) {
            continue;
        }
        const int around = countMinesAround(currentRow, currentColumn);
        delete cells_[static_cast<std::size_t>(position)];
        cells_[static_cast<std::size_t>(position)] = new OpenCell(around);
        openedSafeCells_++;
        if (around == 0) {
            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    if (dr != 0 || dc != 0) {
                        queue.push({currentRow + dr, currentColumn + dc});
                    }
                }
            }
        }
    }
}

void Minesweeper::toggleFlag(int row, int column) {
    if (valid(row, column) && !lost_ && !won() &&
        !cells_[static_cast<std::size_t>(index(row, column))]->isOpen()) {
        cells_[static_cast<std::size_t>(index(row, column))]->toggleFlag();
    }
}

void Minesweeper::print(bool showMines) const {
    std::cout << std::endl << "   ";
    for (int column = 0; column < columns_; column++) {
        std::cout << column % 10 << ' ';
    }
    std::cout << std::endl;
    for (int row = 0; row < rows_; row++) {
        std::cout << (row % 10) << "  ";
        for (int column = 0; column < columns_; column++) {
            const int position = index(row, column);
            const Cell& cell = *cells_[static_cast<std::size_t>(position)];
            if (showMines && mineMap_[static_cast<std::size_t>(position)] && !cell.isOpen()) {
                std::cout << "* ";
            } else {
                std::cout << cell.symbol() << ' ';
            }
        }
        std::cout << std::endl;
    }
}

bool Minesweeper::won() const {
    return openedSafeCells_ == rows_ * columns_ - mines_;
}

bool Minesweeper::lost() const { return lost_; }
int Minesweeper::rows() const { return rows_; }
int Minesweeper::columns() const { return columns_; }
int Minesweeper::mineCount() const { return mines_; }
int Minesweeper::openedSafeCells() const { return openedSafeCells_; }
