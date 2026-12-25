#include "MaximumAverageSubarrayI_643.h"
#include <algorithm>
#include <cstddef>

using namespace std;

double MaximumAverageSubarrayI_643::findMaxAverage(const vector<int>& nums, int k)
{
    int windowSum = 0;
    for (int i = 0; i < k; ++i) {
        windowSum += nums[i];
    }

    int maxSum = windowSum;
    for (int i = k; i < ssize(nums); ++i) {
        windowSum += nums[i] - nums[i - k];
        maxSum = max(maxSum, windowSum);
    }

    return static_cast<double>(maxSum) / k;
}
