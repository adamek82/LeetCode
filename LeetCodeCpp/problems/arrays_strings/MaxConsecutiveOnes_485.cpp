#include "MaxConsecutiveOnes_485.h"
#include <algorithm>

using namespace std;

int MaxConsecutiveOnes_485::findMaxConsecutiveOnes(const vector<int>& nums)
{
    int best = 0;
    int count = 0;

    for (const int num : nums) {
        if (num == 1) {
            best = max(best, ++count);
        } else {
            count = 0;
        }
    }

    return best;
}
