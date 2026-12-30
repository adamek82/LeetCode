#include "FindAllNumbersDisappearedInAnArray_448.h"
#include <cstdlib>
#include <iterator>

using namespace std;

vector<int> FindAllNumbersDisappearedInAnArray_448::findDisappearedNumbers(vector<int>& nums)
{
    vector<int> ans;

    // Mark value v at index v - 1; abs keeps repeated visits from undoing a mark.
    for (const int num : nums) {
        const int index = abs(num) - 1;
        nums[index] = -abs(nums[index]);
    }

    for (int i = 0; i < ssize(nums); ++i) {
        if (nums[i] > 0) {
            ans.push_back(i + 1);
        }
    }

    return ans;
}
