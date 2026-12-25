#include "FindCenterOfStarGraph_1791.h"

using namespace std;

int FindCenterOfStarGraph_1791::findCenter(const vector<vector<int>>& edges)
{
    // Any two edges of a star share only the center.
    const int candidate = edges[0][0];
    return candidate == edges[1][0] || candidate == edges[1][1]
        ? candidate
        : edges[0][1];
}
