#include "RemoveDuplicates_26.h"
#include <iterator>

using namespace std;

int RemoveDuplicates_26::removeDuplicates(vector<int>& nums)
{
    if (nums.empty()) {
        return 0;
    }

    int write = 1;

    for (int read = 1; read < ssize(nums); ++read) {
        if (nums[read] != nums[write - 1]) {
            nums[write++] = nums[read];
        }
    }

    return write;
}
