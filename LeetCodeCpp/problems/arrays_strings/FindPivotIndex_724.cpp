#include "FindPivotIndex_724.h"
#include <iterator>
#include <numeric>

using namespace std;

int FindPivotIndex_724::pivotIndex(const vector<int>& nums)
{
    int leftSum = 0;
    int rightSum = accumulate(nums.begin(), nums.end(), 0);

    for (int i = 0; i < ssize(nums); ++i) {
        rightSum -= nums[i];

        if (leftSum == rightSum) {
            return i;
        }

        leftSum += nums[i];
    }

    return -1;
}
