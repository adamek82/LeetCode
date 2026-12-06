#include "PacificAtlanticWaterFlow_417.h"

#include <array>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

vector<vector<int>> PacificAtlanticWaterFlow_417::pacificAtlantic(vector<vector<int>>& heights)
{
    if (heights.empty() || heights[0].empty()) {
        return {};
    }

    const int rows = static_cast<int>(heights.size());
    const int cols = static_cast<int>(heights[0].size());

    // Reverse-flow BFS: from ocean borders to cells that can flow into that ocean.
    const auto pacific = bfs(heights, 0, 0);
    const auto atlantic = bfs(heights, rows - 1, cols - 1);

    vector<vector<int>> result;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (pacific[r][c] && atlantic[r][c]) {
                result.push_back({r, c});
            }
        }
    }

    return result;
}

vector<vector<bool>> PacificAtlanticWaterFlow_417::bfs(
    const vector<vector<int>>& heights,
    int startRow, int startCol)
{
    static constexpr array<pair<int, int>, 4> directions{{
        {-1, 0}, {1, 0}, {0, -1}, {0, 1}
    }};

    const int rows = static_cast<int>(heights.size());
    const int cols = static_cast<int>(heights[0].size());

    vector<vector<bool>> visited(rows, vector<bool>(cols, false));
    queue<pair<int, int>> q;

    for (int r = 0; r < rows; ++r) {
        q.emplace(r, startCol);
        visited[r][startCol] = true;
    }

    for (int c = 0; c < cols; ++c) {
        if (c != startCol) {
            q.emplace(startRow, c);
            visited[startRow][c] = true;
        }
    }

    while (!q.empty()) {
        const auto [r, c] = q.front();
        q.pop();

        for (const auto& [dr, dc] : directions) {
            const int nr = r + dr;
            const int nc = c + dc;

            if (nr >= 0 && nr < rows
                && nc >= 0 && nc < cols
                && !visited[nr][nc]
                && heights[nr][nc] >= heights[r][c]) {
                visited[nr][nc] = true;
                q.emplace(nr, nc);
            }
        }
    }

    return visited;
}
