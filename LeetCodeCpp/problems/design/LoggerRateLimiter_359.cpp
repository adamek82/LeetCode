#include "LoggerRateLimiter_359.h"

using namespace std;

bool LoggerRateLimiter_359::shouldPrintMessage(int timestamp, string message)
{
    auto [it, inserted] = lastPrinted.try_emplace(message, timestamp);

    if (inserted || timestamp - it->second >= 10) {
        it->second = timestamp;
        return true;
    }

    return false;
}
