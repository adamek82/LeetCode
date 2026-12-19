#include "Search2DMatrix_74.h"

using namespace std;

bool Search2DMatrix_74::searchMatrix(vector<vector<int>> &matrix, int target)
{
    if (matrix.empty() || matrix[0].empty()) {
        return false;
    }

    const int m = static_cast<int>(matrix.size());
    const int n = static_cast<int>(matrix[0].size());

    int left = 0, right = m * n - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        int mid_value = matrix[mid / n][mid % n];

        if (mid_value == target) {
            return true;
        } else if (mid_value < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return false;
}
