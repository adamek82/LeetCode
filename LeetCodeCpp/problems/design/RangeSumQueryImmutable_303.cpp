#include "RangeSumQueryImmutable_303.h"
#include <numeric>

using namespace std;

NumArray::NumArray(const vector<int>& nums)
    : prefix(nums.size() + 1)
{
    // Leave prefix[0] at zero to avoid a special case for left == 0 in sumRange.
    partial_sum(nums.begin(), nums.end(), prefix.begin() + 1);
}

int NumArray::sumRange(int left, int right) const
{
    return prefix[right + 1] - prefix[left];
}
