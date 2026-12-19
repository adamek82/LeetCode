#include "ContainsDuplicate_217.h"
#include <unordered_set>

using namespace std;

bool ContainsDuplicate_217::containsDuplicate(const vector<int>& nums)
{
    unordered_set<int> seen;
    seen.reserve(nums.size()); // Avoid rehashing during insertions.
    for (int x : nums) {
        if (!seen.insert(x).second) { // already present
            return true;
        }
    }
    return false;
}
