#include "StoneRemovalGame_3360.h"

using namespace std;

bool StoneRemovalGame_3360::canAliceWin(int n)
{
    int stones = 10;
    while (n >= stones) {
        n -= stones--;
    }

    // Alice wins after an odd number of successful moves (10 - stones).
    return stones % 2 == 1;
}
