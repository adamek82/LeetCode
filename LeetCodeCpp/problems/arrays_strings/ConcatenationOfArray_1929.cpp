#include "ConcatenationOfArray_1929.h"

using namespace std;

vector<int> ConcatenationOfArray_1929::getConcatenation_Insert(const vector<int>& nums) const
{
    vector<int> ans;
    ans.reserve(2 * nums.size());

    ans.insert(ans.end(), nums.begin(), nums.end());
    ans.insert(ans.end(), nums.begin(), nums.end());

    return ans;
}

vector<int> ConcatenationOfArray_1929::getConcatenation_Loops(const vector<int>& nums) const
{
    vector<int> ans;
    ans.reserve(2 * nums.size());

    for (const int num : nums) {
        ans.push_back(num);
    }
    for (const int num : nums) {
        ans.push_back(num);
    }

    return ans;
}
