#include "FirstUniqueCharacterInAString_387.h"
#include <array>
#include <iterator>

using namespace std;

int FirstUniqueCharacterInAString_387::firstUniqChar(const string& s)
{
    array<int, 26> count{}; // {} is required to zero-initialize all counters.

    for (const char c : s)
        ++count[c - 'a'];

    for (int i = 0; i < ssize(s); ++i)
        if (count[s[i] - 'a'] == 1)
            return i;

    return -1;
}
