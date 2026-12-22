#include "TestsOther.h"

#include <climits>
#include <string>
#include <vector>

#include "tests/test_cases/TestCasesOther.h"
#include "tests/framework/TestUtils.h"

#include "problems/other/AddTwoIntegers_2235.h"
#include "problems/other/FindCelebrity_277.h"
#include "problems/other/PalindromeNumber_9.h"
#include "problems/other/StoneRemovalGame_3360.h"
#include "problems/other/ValidNumber_65.h"

using namespace std;
using namespace TestCases;
using namespace TestUtils;

namespace {

/* Problems that do not fit cleanly into the main technique-based categories */

bool addTwoIntegers_2235_tests()
{
    const vector<AddTwoIntegersTestCase> testCases = {
        // Problem statement examples
        {12, 5, 17},
        {-10, 4, -6},

        {0, 0, 0},
        {0, 100, 100},
        {-100, 0, -100},
        {100, 100, 200},
        {-100, -100, -200},
        {100, -100, 0},
        {-4, 10, 6},
    };

    AddTwoIntegers_2235 solver;

    for (size_t i = 0; i < testCases.size(); ++i) {
        const auto& tc = testCases[i];

        const int got = solver.sum(tc.num1, tc.num2);

        const string label =
            "Add Two Integers 2235 Test " + to_string(i + 1) +
            " (num1=" + to_string(tc.num1) + ", num2=" + to_string(tc.num2) + ")";
        REQUIRE_ASSERT(assertEqScalar(label, tc.expected, got));
    }

    return true;
}

bool palindromeNumber_9_tests()
{
    const vector<PalindromeNumberTestCase> testCases = {
        // Problem statement examples
        {121, true},
        {-121, false},
        {10, false},

        {0, true},
        {7, true},
        {1221, true},
        {1001, true},
        {1231, false},
        {2147447412, true}, // Largest palindrome within the 32-bit signed range
        {INT_MIN, false},
        {INT_MAX, false},
    };

    PalindromeNumber_9 solver;

    for (size_t i = 0; i < testCases.size(); ++i) {
        const auto& tc = testCases[i];

        const bool got = solver.isPalindrome(tc.x);

        const string label =
            "Palindrome Number 9 Test " + to_string(i + 1) +
            " (x=" + to_string(tc.x) + ")";
        REQUIRE_ASSERT(assertEqScalar(label, tc.expected, got));
    }

    return true;
}

bool stoneRemovalGame_3360_tests()
{
    const vector<StoneRemovalGameTestCase> testCases = {
        // Problem statement examples
        {12, true},
        {1, false},

        // Immediately before and at each move threshold
        {9, false},
        {10, true},
        {18, true},
        {19, false},
        {26, false},
        {27, true},
        {33, true},
        {34, false},
        {39, false},
        {40, true},
        {44, true},
        {45, false},
        {48, false},
        {49, true},
        {50, true},
    };

    StoneRemovalGame_3360 solver;

    for (size_t i = 0; i < testCases.size(); ++i) {
        const auto& tc = testCases[i];
        const bool got = solver.canAliceWin(tc.n);

        const string label =
            "Stone Removal Game 3360 Test " + to_string(i + 1) +
            " (n=" + to_string(tc.n) + ")";
        REQUIRE_ASSERT(assertEqScalar(label, tc.expected, got));
    }

    return true;
}

bool findCelebrity_277_tests()
{
    vector<FindCelebrityTestCase> testCases = {
        // 1 is the celebrity
        {{{0, 1}, {0, 0}}, 1},

        // Single person is trivially the celebrity
        {{{0}}, 0},

        // No celebrity: 0 and 1 know each other
        {{{0, 1}, {1, 0}}, -1},

        // 2 is the celebrity
        {
            {
                {0, 1, 1},
                {0, 0, 1},
                {0, 0, 0},
            },
            2,
        },

        // No celebrity: candidate 2 knows 0
        {
            {
                {0, 1, 1},
                {0, 0, 1},
                {1, 0, 0},
            },
            -1,
        },

        // 3 is the celebrity
        {
            {
                {0, 1, 1, 1},
                {0, 0, 1, 1},
                {0, 0, 0, 1},
                {0, 0, 0, 0},
            },
            3,
        },

        // Larger case: 6 is the celebrity
        {
            {
                {0, 1, 1, 1, 1, 1, 1},
                {0, 0, 1, 1, 1, 1, 1},
                {0, 0, 0, 1, 1, 1, 1},
                {0, 0, 0, 0, 1, 1, 1},
                {0, 0, 0, 0, 0, 1, 1},
                {0, 0, 0, 0, 0, 0, 1},
                {0, 0, 0, 0, 0, 0, 0},
            },
            6,
        },
    };

    for (size_t i = 0; i < testCases.size(); ++i) {
        const auto& tc = testCases[i];

        FindCelebrity_277 sol;
        sol.knowsMatrix = tc.matrix;

        int got = sol.findCelebrity(static_cast<int>(tc.matrix.size()));

        const string label = "Find Celebrity 277 Test " + to_string(i + 1);
        REQUIRE_ASSERT(assertEqScalar(label, tc.expected, got));
    }

    return true;
}

bool validNumber_65_tests()
{
    vector<ValidNumberTestCase> testCases = {
        // Valid integers / decimals
        {"0", true},
        {"2", true},
        {"0089", true},
        {"-0.1", true},
        {"+3.14", true},
        {"4.", true},
        {"-.9", true},

        // Valid exponent forms
        {"2e10", true},
        {"-90E3", true},
        {"3e+7", true},
        {"+6e-1", true},
        {"53.5e93", true},
        {"-123.456e789", true},

        // Invalid forms
        {"e", false},
        {".", false},
        {"abc", false},
        {"1a", false},
        {"99e2.5", false},
        {"1e", false},
        {"e3", false},
        {"--6", false},
        {"-+3", false},
        {"95a54e53", false},
        {"+.", false},
        {".e1", false},
        {"6e6.5", false},
    };

    ValidNumber_65 solver;

    for (size_t i = 0; i < testCases.size(); ++i) {
        const auto& tc = testCases[i];

        bool got = solver.isNumber(tc.input);

        const string label =
            "Valid Number 65 Test " + to_string(i + 1) +
            " [\"" + tc.input + "\"]";
        REQUIRE_ASSERT(assertEqScalar(label, tc.expected, got));
    }

    return true;
}

} // namespace

namespace TestsOther {

vector<TestRegistry::Entry> getTests()
{
    return {
        // Problems that do not fit cleanly into the main technique-based categories
        TEST(2235, "Add Two Integers", addTwoIntegers_2235_tests),
        TEST(9,   "Palindrome Number",  palindromeNumber_9_tests),
        TEST(3360, "Stone Removal Game", stoneRemovalGame_3360_tests),
        TEST(277, "Find the Celebrity", findCelebrity_277_tests),
        TEST(65,  "Valid Number",       validNumber_65_tests),
    };
}

} // namespace TestsOther
