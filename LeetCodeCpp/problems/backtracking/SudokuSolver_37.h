#pragma once
#include <utility>
#include <vector>

class SudokuSolver_37 {
public:
    // Implementation 1: plain backtracking with row/column/box scanning.
    void solveSudoku_PlainBacktracking(std::vector<std::vector<char>>& board);

    // Implementation 2: backtracking with bit masks and MRV-style choice.
    void solveSudoku_BitMasks(std::vector<std::vector<char>>& board);

private:
    // Plain backtracking helpers
    bool backtrackPlain(std::vector<std::vector<char>>& board);
    bool isValidPlain(const std::vector<std::vector<char>>& board, int row, int col, char ch);

    // Bit-mask backtracking helpers
    bool backtrackBitMasks(std::vector<std::vector<char>>& board,
                           std::vector<std::pair<int, int>>& empty,
                           int pos,
                           int rowMask[9],
                           int colMask[9],
                           int boxMask[9]);

    int boxIndex(int row, int col);
};
