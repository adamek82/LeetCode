#include "LoggerRateLimiter_359.h"

#include <utility>

using namespace std;

bool LoggerRateLimiter_359::shouldPrintMessage(int timestamp, string message)
{
    auto [it, inserted] = lastPrinted.try_emplace(move(message), timestamp);

    if (inserted || timestamp - it->second >= 10) {
        it->second = timestamp;
        return true;
    }

    return false;
}

bool LoggerRateLimiter_359_SlidingWindow::shouldPrintMessage(int timestamp, string message)
{
    while (!printed.empty() && timestamp - printed.front().first >= 10) {
        active.erase(printed.front().second);
        printed.pop();
    }

    if (!active.insert(message).second) {
        return false;
    }

    printed.emplace(timestamp, move(message));
    return true;
}
