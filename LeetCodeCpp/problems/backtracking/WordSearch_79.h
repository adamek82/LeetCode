#pragma once
#include <cstddef>
#include <vector>
#include <string>

class WordSearch_79 {
public:
    bool exist(std::vector<std::vector<char>>& board, std::string word);
private:
    bool backtrack(std::vector<std::vector<char>>& board,
    const std::string& word,
    std::size_t row,
    std::size_t col,
    std::size_t index);
};
