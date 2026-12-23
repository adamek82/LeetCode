#pragma once

#include <optional>
#include <string>
#include <variant>
#include <vector>

namespace TestCases {

// 359. Logger Rate Limiter
struct LoggerRateLimiterTestCase {
    std::vector<std::string> operations;
    std::vector<std::vector<std::variant<int, std::string>>> arguments;
    std::vector<std::optional<bool>> expected;
};

// 855. Exam Room
struct ExamRoomTestCase {
    std::vector<std::string> operations;
    std::vector<std::vector<int>> arguments;
    std::vector<std::optional<int>> expected;
};

} // namespace TestCases
