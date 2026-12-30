#include "ValidAnagram_242.h"
#include <unordered_map>
#include <vector>

using namespace std;

bool ValidAnagram_242::isAnagram(string s, string t)
{
    if (s.length() != t.length()) {
        return false;
    }

    vector<int> count(26, 0);

    for (const char c : s) {
        count[c - 'a']++;
    }

    for (const char c : t) {
        if (--count[c - 'a'] < 0) {
            return false;
        }
    }

    return true;
}

// Assumes valid, already-decoded UTF-32 input and compares code point frequencies.
// No normalization, case folding, or grapheme cluster handling is performed.
// Expected O(n) time and O(k) space for k distinct code points.
bool ValidAnagram_242::isAnagram(const u32string& s, const u32string& t)
{
    if (s.size() != t.size()) {
        return false;
    }

    unordered_map<char32_t, int> count;

    for (char32_t c : s) {
        ++count[c];
    }

    for (char32_t c : t) {
        if (--count[c] < 0) {
            return false;
        }
    }

    return true;
}
