#pragma once

#include <optional>
#include <string>
#include <variant>
#include <vector>

namespace TestCases {

// 303. Range Sum Query - Immutable
struct RangeSumQueryImmutableQuery {
    int left;
    int right;
    int expected;
};

struct RangeSumQueryImmutableTestCase {
    std::vector<int> nums;
    std::vector<RangeSumQueryImmutableQuery> queries;
};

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
