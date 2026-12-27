#include "RomanToInteger_13.h"

using namespace std;

namespace {

constexpr int value(char c) noexcept
{
    switch (c) {
        case 'I': return 1;
        case 'V': return 5;
        case 'X': return 10;
        case 'L': return 50;
        case 'C': return 100;
        case 'D': return 500;
        case 'M': return 1000;
        default: return 0;
    }
}

}

int RomanToInteger_13::romanToInt(const string& s)
{
    int result = 0;
    int previous = 0;

    for (auto it = s.rbegin(); it != s.rend(); ++it) {
        const int current = value(*it);
        result += current < previous ? -current : current;
        previous = current;
    }

    return result;
}
