#ifndef LABA5_MINESWEEPER_H
#define LABA5_MINESWEEPER_H

#include <random>
#include <string>
#include <vector>

class Cell {
public:
    virtual ~Cell() = default;

    virtual char symbol() const = 0;
    virtual bool isOpen() const = 0;
    virtual bool isMine() const = 0;
    virtual void open() = 0;
    virtual void toggleFlag() = 0;
};

class ClosedCell final : public Cell {
public:
    explicit ClosedCell(bool mine = false);

    char symbol() const override;
    bool isOpen() const override;
    bool isMine() const override;
    void open() override;
    void toggleFlag() override;

private:
    bool mine_;
    bool flagged_ = false;
};

class OpenCell final : public Cell {
public:
    explicit OpenCell(int minesAround = 0, bool mine = false);

    char symbol() const override;
    bool isOpen() const override;
    bool isMine() const override;
    void open() override;
    void toggleFlag() override;

private:
    int minesAround_;
    bool mine_;
};

class Minesweeper {
public:
    Minesweeper(int rows, int columns, int mines, unsigned seed = std::random_device{}());
    ~Minesweeper();

    void print(bool showMines = false) const;
    bool open(int row, int column);
    void toggleFlag(int row, int column);
    bool won() const;
    bool lost() const;
    int rows() const;
    int columns() const;
    int mineCount() const;
    int openedSafeCells() const;

private:
    int index(int row, int column) const;
    bool valid(int row, int column) const;
    int countMinesAround(int row, int column) const;
    void revealEmptyArea(int row, int column);
    void generate(unsigned seed, int safeRow, int safeColumn);

    int rows_;
    int columns_;
    int mines_;
    int openedSafeCells_ = 0;
    bool lost_ = false;
    bool generated_ = false;
    unsigned seed_;
    std::vector<bool> mineMap_;
    std::vector<Cell*> cells_;
};

#endif
