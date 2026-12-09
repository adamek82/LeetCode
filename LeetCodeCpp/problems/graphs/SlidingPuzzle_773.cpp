#include "SlidingPuzzle_773.h"

#include <queue>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

int SlidingPuzzle_773::slidingPuzzle(vector<vector<int>>& board)
{
    string start;
    start.reserve(6);

    for (const auto& row : board) {
        for (int value : row) {
            start += char('0' + value);
        }
    }

    const string target = "123450";

    // 0 1 2
    // 3 4 5
    static const vector<vector<int>> neighbors = {
        {1, 3},
        {0, 2, 4},
        {1, 5},
        {0, 4},
        {1, 3, 5},
        {2, 4}
    };

    queue<string> q;
    unordered_set<string> visited;

    q.push(start);
    visited.insert(start);

    int steps = 0;

    while (!q.empty()) {
        const size_t levelSize = q.size();

        for (size_t i = 0; i < levelSize; ++i) {
            string current = q.front();
            q.pop();

            if (current == target) {
                return steps;
            }

            const int zeroPos = static_cast<int>(current.find('0'));

            for (int nextPos : neighbors[zeroPos]) {
                string nextState = current;
                swap(nextState[zeroPos], nextState[nextPos]);

                if (visited.insert(nextState).second) {
                    q.push(nextState);
                }
            }
        }

        ++steps;
    }

    return -1;
}
