#pragma once

#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>

class LoggerRateLimiter_359 {
public:
    bool shouldPrintMessage(int timestamp, std::string message);

private:
    std::unordered_map<std::string, int> lastPrinted;
};

// Requires nondecreasing timestamps; evicts expired messages on each call.
class LoggerRateLimiter_359_SlidingWindow {
public:
    bool shouldPrintMessage(int timestamp, std::string message);

private:
    std::queue<std::pair<int, std::string>> printed;
    std::unordered_set<std::string> active;
};
