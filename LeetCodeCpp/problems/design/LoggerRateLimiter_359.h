#pragma once

#include <string>
#include <unordered_map>

class LoggerRateLimiter_359 {
public:
    bool shouldPrintMessage(int timestamp, std::string message);

private:
    std::unordered_map<std::string, int> lastPrinted;
};
