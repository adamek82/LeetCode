#include "RunningSumOf1dArray_1480.h"
#include <iterator>

using namespace std;

vector<int> RunningSumOf1dArray_1480::runningSum(const vector<int>& nums)
{
    vector<int> ans;
    ans.reserve(nums.size());

    int sum = 0;
    for (const int num : nums) {
        sum += num;
        ans.push_back(sum);
    }

    return ans;
}
