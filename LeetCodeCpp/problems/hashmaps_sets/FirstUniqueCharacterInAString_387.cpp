#include "FirstUniqueCharacterInAString_387.h"
#include <array>
#include <cstddef>

using namespace std;

int FirstUniqueCharacterInAString_387::firstUniqChar(const string& s)
{
    array<int, 26> count{};

    for (const char c : s)
        ++count[c - 'a'];

    for (size_t i = 0; i < s.size(); ++i)
        if (count[s[i] - 'a'] == 1)
            return static_cast<int>(i);

    return -1;
}
