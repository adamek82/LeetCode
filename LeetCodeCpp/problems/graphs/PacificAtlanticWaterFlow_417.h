#pragma once

#include <vector>

class PacificAtlanticWaterFlow_417 {
public:
    std::vector<std::vector<int>> pacificAtlantic(
        std::vector<std::vector<int>>& heights);

private:
    static std::vector<std::vector<bool>> bfs(
        const std::vector<std::vector<int>>& heights,
        int startRow, int startCol);
};
