#include "WallsAndGates_286.h"

#include <array>
#include <limits>
#include <queue>
#include <utility>

using namespace std;

void WallsAndGates_286::wallsAndGates(vector<vector<int>>& rooms)
{
    if (rooms.empty() || rooms.front().empty()) {
        return;
    }

    static constexpr int emptyRoom = numeric_limits<int>::max();
    static constexpr array<pair<int, int>, 4> directions{{
        {0, 1},
        {1, 0},
        {0, -1},
        {-1, 0},
    }};

    const int m = static_cast<int>(rooms.size());
    const int n = static_cast<int>(rooms.front().size());

    queue<pair<int, int>> cells;

    for (int r = 0; r < m; ++r) {
        for (int c = 0; c < n; ++c) {
            if (rooms[r][c] == 0) {
                cells.emplace(r, c);
            }
        }
    }

    while (!cells.empty()) {
        const auto [r, c] = cells.front();
        cells.pop();

        for (const auto [dr, dc] : directions) {
            const int nr = r + dr;
            const int nc = c + dc;

            if (nr < 0 || nr >= m ||
                nc < 0 || nc >= n ||
                rooms[nr][nc] != emptyRoom) {
                continue;
            }

            rooms[nr][nc] = rooms[r][c] + 1;
            cells.emplace(nr, nc);
        }
    }
}
