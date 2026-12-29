#include "MoveZeroes_283.h"
#include <iterator>
#include <utility>

using namespace std;

void MoveZeroes_283::moveZeroes_Compact(vector<int>& nums)
{
    int pos = 0;

    for (const int num : nums)
        if (num != 0)
            nums[pos++] = num;

    while (pos < ssize(nums))
        nums[pos++] = 0;
}

void MoveZeroes_283::moveZeroes_Swap(vector<int>& nums)
{
    int pos = 0;

    for (int i = 0; i < ssize(nums); ++i) {
        if (nums[i] != 0) {
            if (i != pos) {
                swap(nums[i], nums[pos]);
            }
            ++pos;
        }
    }
}

void MoveZeroes_283::moveZeroes_SkipUnchangedWrites(vector<int>& nums)
{
    int pos = 0;

    for (const int num : nums) {
        if (num != 0) {
            if (nums[pos] != num) {
                nums[pos] = num;
            }
            ++pos;
        }
    }

    while (pos < ssize(nums)) {
        if (nums[pos] != 0) {
            nums[pos] = 0;
        }
        ++pos;
    }
}
