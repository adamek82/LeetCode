#include "FindTheIndexOfTheFirstOccurrenceInAString_28.h"
#include <iterator>

using namespace std;

int FindTheIndexOfTheFirstOccurrenceInAString_28::strStr(const string& haystack, const string& needle)
{
    for (int i = 0; i <= ssize(haystack) - ssize(needle); ++i)
        if (haystack.substr(i, needle.size()) == needle)
            return i;

    return -1;
}
