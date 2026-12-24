#include "ValidAnagram_242.h"
#include <vector>

using namespace std;

bool ValidAnagram_242::isAnagram(string s, string t)
{
    if (s.length() != t.length()) {
        return false;
    }

    vector<int> count(26, 0);

    for (char c : s) {
        count[c - 'a']++;
    }

    for (char c : t) {
        if (--count[c - 'a'] < 0) {
            return false;
        }
    }

    return true;
}
