#include "TwoSum_1.h"
#include <unordered_map>

vector<int> TwoSum_1::twoSum(const vector<int>& nums, int target)
{
    unordered_map<int, int> seen;
    seen.reserve(nums.size());

    for (int i = 0; i < std::ssize(nums); ++i) {
        const int x = nums[i];

        if (auto it = seen.find(target - x); it != seen.end()) {
            return {it->second, i};
        }
        seen.emplace(x, i);
    }

    return {};
}
