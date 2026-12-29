#include "PowerOfTwo_231.h"

using namespace std;

bool PowerOfTwo_231::isPowerOfTwo(int n)
{
    // A positive power of two has one set bit; n & (n - 1) clears the lowest set bit.
    // The positivity check also prevents subtracting 1 from INT_MIN.
    return n > 0 && (n & (n - 1)) == 0;
}
