#include "MajorityElement_169.h"

#include <limits>
#include <unordered_map>

using namespace std;

int MajorityElement_169::majorityElementBoyerMoore(const vector<int>& nums) const
{
    int candidate = nums.front();
    int count = 0;

    for (const int num : nums) {
        if (count == 0) {
            candidate = num;
        }

        count += num == candidate ? 1 : -1;
    }

    return candidate;
}

int MajorityElement_169::majorityElementHashmap(const vector<int>& nums) const
{
    unordered_map<int, size_t> frequencies;
    frequencies.reserve(nums.size());

    const size_t majorityThreshold = nums.size() / 2;

    for (const int num : nums) {
        const size_t frequency = ++frequencies[num];

        if (frequency > majorityThreshold) {
            return num;
        }
    }

    return nums.front();
}

int MajorityElement_169::majorityElementBitCounting(const vector<int>& nums) const
{
    constexpr int BIT_COUNT = numeric_limits<unsigned int>::digits;
    const size_t majorityThreshold = nums.size() / 2;
    unsigned int result = 0;

    for (int bit = 0; bit < BIT_COUNT; ++bit) {
        const unsigned int mask = 1u << bit;
        size_t ones = 0;

        for (const int num : nums) {
            if ((num & mask) != 0) {
                ++ones;
            }
        }

        if (ones > majorityThreshold) {
            result |= mask;
        }
    }

    return static_cast<int>(result);
}
