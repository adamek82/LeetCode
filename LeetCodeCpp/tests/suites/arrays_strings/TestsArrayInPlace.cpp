#include "TestsArrayInPlace.h"

#include <algorithm>
#include <climits>
#include <iterator>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

#include "tests/test_cases/TestCasesArraysStrings.h"
#include "tests/framework/TestUtils.h"

#include "problems/arrays_strings/RemoveDuplicates_26.h"
#include "problems/arrays_strings/RemoveElement_27.h"
#include "problems/arrays_strings/MoveZeroes_283.h"
#include "problems/arrays_strings/FindAllNumbersDisappearedInAnArray_448.h"
#include "problems/arrays_strings/MergeSortedArray_88.h"
#include "problems/arrays_strings/RemoveDuplicatesFromSortedArrayII_80.h"
#include "problems/arrays_strings/RotateArray_189.h"

#include "problems/arrays_strings/PascalsTriangle_118.h"
#include "problems/arrays_strings/SortColors_75.h"
#include "problems/arrays_strings/ProductOfArrayExceptSelf.h"
#include "problems/arrays_strings/HIndex_274.h"

#include "problems/arrays_strings/RotateImage_48.h"
#include "problems/arrays_strings/SpiralMatrix_54.h"
#include "problems/arrays_strings/SetMatrixZeroes_73.h"

using namespace std;
using namespace TestCases;
using namespace TestUtils;

namespace {

/* In-place array updates and two-pointer style compaction/merge */

bool removeDuplicatesFromSortedArray_26_tests()
{
    vector<RemoveDuplicates26TestCase> tests = {
        {{1,1,2},                             {1,2}},
        {{0,0,1,1,1,2,2,3,3,4},               {0,1,2,3,4}},
        {{42},                                {42}},
        {{7,7,7},                             {7}},
        {{-1,0,1},                            {-1,0,1}},
        {{-3,-3,-2,-2,-2,-1,-1,0,0,0,1,1,2},  {-3,-2,-1,0,1,2}}
    };

    RemoveDuplicates_26 sol;
    vector<int> a; // reuse to avoid realloc chatter

    for (size_t i = 0; i < tests.size(); ++i) {
        a = tests[i].nums; // the solver mutates in place
        int k = sol.removeDuplicates(a);

        const string label = "Remove Duplicates 26 Test " + to_string(i + 1);
        REQUIRE_ASSERT(assertEqVIntPrefix(label, tests[i].expected, a, k));
    }

    return true;
}

bool removeElement_27_tests()
{
    vector<RemoveElementTestCase> cases = {
        {{3,2,2,3},           3, 2, {2,2}},           // example 1
        {{0,1,2,2,3,0,4,2},   2, 5, {0,0,1,3,4}},     // example 2
        {{},                  0, 0, {}},              // empty array
        {{1,1,1},             2, 3, {1,1,1}},         // value absent
        {{4,4,4},             4, 0, {}}               // all removed
    };

    RemoveElement_27 remover;

    for (size_t i = 0; i < cases.size(); ++i) {
        auto nums = cases[i].nums;                // copy to mutate
        int  k    = remover.removeElement(nums, cases[i].val);

        // Compare length and (order-insensitive) contents of the kept prefix
        vector<int> got(nums.begin(), nums.begin() + k);
        auto        exp = cases[i].expected;
        sort(got.begin(), got.end());
        sort(exp.begin(), exp.end());

        const string base = "Remove Element 27 Test " + to_string(i + 1);
        REQUIRE_ASSERT(assertEqScalar(base + " [k]", cases[i].expectedK, k));
        REQUIRE_ASSERT(assertEqVIntExact(base + " [elems unordered]", exp, got));
    }

    return true;
}

bool moveZeroes_283_tests()
{
    vector<MoveZeroesTestCase> testCases = {
        // Problem statement examples
        {{0, 1, 0, 3, 12}, {1, 3, 12, 0, 0}},
        {{0}, {0}},

        {{7}, {7}},
        {{0, 0, 0, 0}, {0, 0, 0, 0}},
        {{3, -1, 3, 2}, {3, -1, 3, 2}},
        {{0, 0, -2, -2, 5}, {-2, -2, 5, 0, 0}},
        {{4, 4, 0, 0}, {4, 4, 0, 0}},
        {{0, 1, 0, 1, 0, 2}, {1, 1, 2, 0, 0, 0}},
        {{0, INT_MIN, 0, INT_MAX, -1, 0}, {INT_MIN, INT_MAX, -1, 0, 0, 0}}
    };

    // Maximum length: zeros followed by a sequence with distinct values.
    MoveZeroesTestCase largeCase = {vector<int>(10'000), vector<int>(10'000)};
    iota(largeCase.nums.begin() + 5'000, largeCase.nums.end(), 1);
    iota(largeCase.expected.begin(), largeCase.expected.begin() + 5'000, 1);
    testCases.push_back(move(largeCase));

    MoveZeroes_283 sol;

    for (int i = 0; i < ssize(testCases); ++i) {
        const auto& tc = testCases[i];

        auto compacted = tc.nums;
        sol.moveZeroes_Compact(compacted);
        auto swapped = tc.nums;
        sol.moveZeroes_Swap(swapped);
        auto skipped = tc.nums;
        sol.moveZeroes_SkipUnchangedWrites(skipped);

        const string label = "Move Zeroes 283 Test " + to_string(i + 1);
        REQUIRE_ASSERT(assertEqVIntExact(label + " [Compact]", tc.expected, compacted));
        REQUIRE_ASSERT(assertEqVIntExact(label + " [Swap]", tc.expected, swapped));
        REQUIRE_ASSERT(assertEqVIntExact(label + " [SkipUnchangedWrites]", tc.expected, skipped));
    }

    return true;
}

bool findAllNumbersDisappearedInAnArray_448_tests()
{
    vector<FindAllNumbersDisappearedInAnArrayTestCase> testCases = {
        {{4, 3, 2, 7, 8, 2, 3, 1}, {5, 6}},
        {{1, 1}, {2}},
        {{1}, {}},
        {{4, 3, 2, 1}, {}},
        {{2, 2}, {1}},
        {{1, 1, 1, 1}, {2, 3, 4}},
        {{4, 4, 4, 4}, {1, 2, 3}},
        {{2, 2, 2, 4, 4, 6}, {1, 3, 5}},
        {{3, 1, 1, 5, 5}, {2, 4}},
    };

    FindAllNumbersDisappearedInAnArrayTestCase largeCase = {
        vector<int>(100'000, 100'000), vector<int>(99'999)
    };
    iota(largeCase.expected.begin(), largeCase.expected.end(), 1);
    testCases.push_back(move(largeCase));

    FindAllNumbersDisappearedInAnArray_448 solver;

    for (size_t i = 0; i < testCases.size(); ++i) {
        const auto& tc = testCases[i];
        auto nums = tc.nums;
        const auto got = solver.findDisappearedNumbers(nums);

        const string label =
            "Find All Numbers Disappeared in an Array 448 Test " + to_string(i + 1);
        REQUIRE_ASSERT(assertEqVIntExact(label, tc.expected, got));
    }

    return true;
}

bool mergeSortedArray_88_tests()
{
    vector<MergeSortedArrayTestCase> cases = {
        {{1,2,3,0,0,0}, 3, {2,5,6}, 3, {1,2,2,3,5,6}},
        {{1},           1, {},       0, {1}},
        {{0},           0, {1},      1, {1}},
        {{2,0},         1, {1},      1, {1,2}},               // reversed order input
        {{-3,-1,0,0,0}, 2, {-2,-2,4},3, {-3,-2,-2,-1,4}}      // negatives & duplicates
    };

    MergeSortedArray_88 merger;

    for (size_t i = 0; i < cases.size(); ++i) {
        auto nums1 = cases[i].nums1; // copy; merge mutates in place
        merger.merge(nums1, cases[i].m, cases[i].nums2, cases[i].n);

        const string label = "Merge Sorted Array 88 Test " + to_string(i + 1);
        REQUIRE_ASSERT(assertEqVIntExact(label, cases[i].expected, nums1));
    }

    return true;
}

bool removeDuplicatesFromSortedArrayII_80_tests()
{
    // Prepare test cases:
    vector<RemoveDuplicatesFromSortedArrayIITestCase> testCases = {
        // 2 examples from the problem statement:
        {{1,1,1,2,2,3}, 5, {1,1,2,2,3}},           // Example 1
        {{0,0,1,1,1,1,2,3,3}, 7, {0,0,1,1,2,3,3}}, // Example 2

        // 3 additional (one corner case):
        {{42}, 1, {42}},                       // Corner: single element
        {{2,2,2,2}, 2, {2,2}},                 // All duplicates
        {{1,1,2,2,2,3,3}, 6, {1,1,2,2,3,3}}    // Mixed duplicates
    };

    RemoveDuplicatesFromSortedArrayII_80 sol;

    for (size_t i = 0; i < testCases.size(); ++i) {
        auto nums = testCases[i].input;           // work on a copy
        int k = sol.removeDuplicates(nums);

        const string base = "Remove Duplicates II 80 Test " + to_string(i + 1);
        REQUIRE_ASSERT(assertEqScalar(base + " [k]", testCases[i].expectedK, k));
        REQUIRE_ASSERT(assertEqVIntPrefix(base + " [prefix]", testCases[i].expected, nums, k));
    }

    return true;
}

bool rotateArray_189_tests()
{
    vector<RotateArrayTestCase> testCases = {
        {{1, 2, 3, 4, 5, 6, 7}, 3, {5, 6, 7, 1, 2, 3, 4}},
        {{-1, -100, 3, 99}, 2, {3, 99, -1, -100}},

        {{42}, 100000, {42}},
        {{}, 3, {}},
        {{1, 2, 3, 4, 5}, 1, {5, 1, 2, 3, 4}},
        {{1, 2, 3, 4, 5}, 4, {2, 3, 4, 5, 1}},
        {{1, 2, 3}, 0, {1, 2, 3}},
        {{1, 2, 3, 4}, 12, {1, 2, 3, 4}},
        {{1, 2, 3, 4, 5, 6}, 100000, {3, 4, 5, 6, 1, 2}},
        {{1, 2, 3, 4, 5, 6, 7, 8, 9}, 6, {4, 5, 6, 7, 8, 9, 1, 2, 3}},
        {{1, 2}, 1, {2, 1}},
        {{INT_MIN, 0, INT_MAX, 0, -1}, 2, {0, -1, INT_MIN, 0, INT_MAX}}
    };

    // 20,000 disjoint cycles; expected output is the suffix followed by the prefix.
    RotateArrayTestCase largeCase = {vector<int>(100000), 40000, vector<int>(100000)};
    iota(largeCase.input.begin(), largeCase.input.end(), 0);
    iota(largeCase.expected.begin(), largeCase.expected.begin() + 40000, 60000);
    iota(largeCase.expected.begin() + 40000, largeCase.expected.end(), 0);
    testCases.push_back(move(largeCase));

    RotateArray_189 solver;

    for (size_t i = 0; i < testCases.size(); ++i) {
        auto nums = testCases[i].input;
        solver.rotateCycles(nums, testCases[i].k);
        auto reversed = testCases[i].input;
        solver.rotateReverse(reversed, testCases[i].k);
        const auto copied = solver.rotateCopy(testCases[i].input, testCases[i].k);

        const string label = "Rotate Array 189 Test " + to_string(i + 1);
        REQUIRE_ASSERT(assertEqVIntExact(label + " [cycles]", testCases[i].expected, nums));
        REQUIRE_ASSERT(assertEqVIntExact(label + " [reverse]", testCases[i].expected, reversed));
        REQUIRE_ASSERT(assertEqVIntExact(label + " [copy]", testCases[i].expected, copied));
    }

    return true;
}

/* Core array techniques: construction, partitioning, and prefix products */

bool pascalsTriangle_118_tests()
{
    vector<PascalsTriangleTestCase> testCases = {
        // examples from the statement
        {1, {{1}}},
        {5, {{1}, {1,1}, {1,2,1}, {1,3,3,1}, {1,4,6,4,1}}},

        // additional cases
        {2, {{1}, {1,1}}},
        {3, {{1}, {1,1}, {1,2,1}}},
        {6, {{1},
                {1,1},
                {1,2,1},
                {1,3,3,1},
                {1,4,6,4,1},
                {1,5,10,10,5,1}}},
        {7, {{1},
                {1,1},
                {1,2,1},
                {1,3,3,1},
                {1,4,6,4,1},
                {1,5,10,10,5,1},
                {1,6,15,20,15,6,1}}}
    };

    PascalsTriangle_118 solver;

    for (size_t i = 0; i < testCases.size(); ++i) {
        auto got = solver.generate(testCases[i].numRows);

        const string label = "Pascal's Triangle 118 Test " + to_string(i + 1);
        REQUIRE_ASSERT(assertEqVVIntExact(label, testCases[i].expected, got));
    }

    return true;
}

bool sortColors_75_tests()
{
    vector<SortColorsTestCase> testCases = {
        {{2, 0, 2, 1, 1, 0}, {0, 0, 1, 1, 2, 2}},
        {{2, 0, 1},          {0, 1, 2}},
        {{0},                {0}},
        {{2, 2, 2, 2},       {2, 2, 2, 2}},
        {{1, 0, 2, 2, 1, 0}, {0, 0, 1, 1, 2, 2}}
    };

    SortColors_75 sol;

    for (size_t i = 0; i < testCases.size(); ++i) {
        auto arr_threeTails = testCases[i].input;
        auto arr_counting   = testCases[i].input;

        sol.sortColors_threeTails(arr_threeTails);
        sol.sortColors_counting(arr_counting);

        const string base = "Sort Colors 75 Test " + to_string(i + 1);
        REQUIRE_ASSERT(assertEqVIntExact(base + " [threeTails]", testCases[i].expected, arr_threeTails));
        REQUIRE_ASSERT(assertEqVIntExact(base + " [counting]",   testCases[i].expected, arr_counting));
    }

    return true;
}

bool productOfArrayExceptSelf_238_tests()
{
    vector<ProductOfArrayExceptSelfTestCase> testCases = {
        // Example 1
        {{1, 2, 3, 4}, {24, 12, 8, 6}},
        // Example 2
        {{-1, 1, 0, -3, 3}, {0, 0, 9, 0, 0}},
        // Corner Case: All ones
        {{1, 1, 1, 1}, {1, 1, 1, 1}},
        // Complex Case 1: Mixed positive and negative numbers
        {{-2, -3, 4, 5}, {-60, -40, 30, 24}},
        // Complex Case 2: Large array
        {{10, 20, 30, 40, 50}, {1200000, 600000, 400000, 300000, 240000}}
    };

    ProductOfArrayExceptSelf solution;

    for (size_t i = 0; i < testCases.size(); ++i) {
        auto got = solution.productExceptSelf(testCases[i].input);

        const string label = "Product Except Self 238 Test " + to_string(i + 1);
        REQUIRE_ASSERT(assertEqVIntExact(label, testCases[i].expected, got));
    }

    return true;
}

bool hIndex_274_tests()
{
    // 5 test cases: the 2 from the LeetCode examples + 3 additional
    vector<HIndexTestCase> testCases = {
        // Example 1
        {{3, 0, 6, 1, 5}, 3},
        // Example 2
        {{1, 3, 1}, 1},

        // Additional (more complex) test cases
        {{10, 8, 5, 4, 3}, 4},  // H-index should be 4
        {{0, 0, 0, 0}, 0},      // H-index should be 0
        {{4, 4, 4, 4, 4}, 4}    // H-index should be 4
    };

    HIndex_274 sol;

    for (size_t i = 0; i < testCases.size(); ++i) {
        int got = sol.hIndex(testCases[i].input);

        const string label = "H-Index 274 Test " + to_string(i + 1);
        REQUIRE_ASSERT(assertEqScalar(label, testCases[i].expected, got));
    }

    return true;
}

/* 2D matrix traversal and in-place matrix transformation */

bool rotateImage_48_tests()
{
    vector<RotateImageTestCase> testCases = {
        // Example 1
        {{{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}, {{7, 4, 1}, {8, 5, 2}, {9, 6, 3}}},
        // Example 2
        {{{5, 1, 9, 11}, {2, 4, 8, 10}, {13, 3, 6, 7}, {15, 14, 12, 16}},
            {{15, 13, 2, 5}, {14, 3, 4, 1}, {12, 6, 8, 9}, {16, 7, 10, 11}}},
        // Additional Test Cases
        {{{1}}, {{1}}},                       // Single element
        {{{1, 2}, {3, 4}}, {{3, 1}, {4, 2}}}, // 2x2 matrix
        {
            {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}},
            {{13, 9, 5, 1}, {14, 10, 6, 2}, {15, 11, 7, 3}, {16, 12, 8, 4}}} // Larger 4x4 matrix
    };

    RotateImage_48 rotator;

    // Transpose-then-reverse variant
    for (size_t i = 0; i < testCases.size(); ++i) {
        auto m = testCases[i].input; // fresh copy
        rotator.rotateTransposeReverse(m);

        const string label =
            "Rotate Image 48 Test " + to_string(i + 1) + " [Transpose+Reverse]";
        REQUIRE_ASSERT(assertEqVVIntExact(label, testCases[i].expected, m));
    }

    // Layer-by-layer ("onion") swap variant
    for (size_t i = 0; i < testCases.size(); ++i) {
        auto m = testCases[i].input; // fresh copy
        rotator.rotateLayerSwap(m);

        const string label =
            "Rotate Image 48 Test " + to_string(i + 1) + " [LayerSwap]";
        REQUIRE_ASSERT(assertEqVVIntExact(label, testCases[i].expected, m));
    }

    return true;
}

bool spiralMatrix_54_tests()
{
    vector<SpiralMatrixTestCase> testCases = {
        // Provided examples
        {{{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}, {1, 2, 3, 6, 9, 8, 7, 4, 5}},
        {{{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}}, {1, 2, 3, 4, 8, 12, 11, 10, 9, 5, 6, 7}},

        // Additional test cases
        // Edge case: Single element matrix
        {{{1}}, {1}},

        // More complicated matrix: Rectangular (more rows)
        {{{1, 2}, {3, 4}, {5, 6}, {7, 8}}, {1, 2, 4, 6, 8, 7, 5, 3}},

        // More complicated matrix: Rectangular (more columns)
        {{{1, 2, 3, 4, 5}, {6, 7, 8, 9, 10}}, {1, 2, 3, 4, 5, 10, 9, 8, 7, 6}},
    };

    SpiralMatrix_54 sm54;

    for (size_t i = 0; i < testCases.size(); ++i) {
        vector<int> result = sm54.spiralOrder(testCases[i].matrix);

        const string label = "Test " + to_string(i + 1);
        REQUIRE_ASSERT(assertEqVIntExact(label, testCases[i].expected, result));
    }

    return true;
}

bool setMatrixZeroes_73_tests()
{
    vector<SetMatrixZeroesTestCase> testCases = {
        {{{1, 1, 1}, {1, 0, 1}, {1, 1, 1}},
            {{1, 0, 1}, {0, 0, 0}, {1, 0, 1}}},
        {{{0, 1, 2, 0}, {3, 4, 5, 2}, {1, 3, 1, 5}},
            {{0, 0, 0, 0}, {0, 4, 5, 0}, {0, 3, 1, 0}}},

        {{{1, 0, 3}, {4, 5, 6}}, {{0, 0, 0}, {4, 0, 6}}},
        {{{1, 2, 3}, {0, 5, 6}}, {{0, 2, 3}, {0, 0, 0}}},

        {{{1, 0, 3}}, {{0, 0, 0}}},
        {{{1}, {0}, {3}}, {{0}, {0}, {0}}},
        {{{0}}, {{0}}},

        {{{0, 2}, {3, 4}}, {{0, 0}, {0, 4}}},
        {{{1, 2, 3}, {4, 0, 6}, {7, 8, 9}, {10, 11, 0}},
            {{1, 0, 0}, {0, 0, 0}, {7, 0, 0}, {0, 0, 0}}},
        {{}, {}}
    };

    SetMatrixZeroes_73 solver;

    for (size_t i = 0; i < testCases.size(); ++i) {
        auto matrix = testCases[i].input;
        solver.setZeroes(matrix);

        const string label = "Set Matrix Zeroes 73 Test " + to_string(i + 1);
        REQUIRE_ASSERT(assertEqVVIntExact(label, testCases[i].expected, matrix));
    }

    return true;
}

} // namespace

namespace TestsArrayInPlace {

vector<TestRegistry::Entry> getTests()
{
    return {
        // In-place array updates and two-pointer style compaction/merge
        TEST(26,  "Remove Duplicates From Sorted Array",    removeDuplicatesFromSortedArray_26_tests),
        TEST(27,  "Remove Element",                         removeElement_27_tests),
        TEST(283, "Move Zeroes",                            moveZeroes_283_tests),
        TEST(448, "Find All Numbers Disappeared in an Array", findAllNumbersDisappearedInAnArray_448_tests),
        TEST(88,  "Merge Sorted Array",                     mergeSortedArray_88_tests),
        TEST(80,  "Remove Duplicates from Sorted Array II", removeDuplicatesFromSortedArrayII_80_tests),
        TEST(189, "Rotate Array",                          rotateArray_189_tests),

        // Core array techniques: construction, partitioning, and prefix products
        TEST(118, "Pascal's Triangle",                      pascalsTriangle_118_tests),
        TEST(75,  "Sort Colors",                            sortColors_75_tests),
        TEST(238, "Product of Array Except Self",           productOfArrayExceptSelf_238_tests),
        TEST(274, "H-Index",                                hIndex_274_tests),

        // 2D matrix traversal and in-place matrix transformation
        TEST(48,  "Rotate Image",                           rotateImage_48_tests),
        TEST(54,  "Spiral Matrix",                          spiralMatrix_54_tests),
        TEST(73,  "Set Matrix Zeroes",                      setMatrixZeroes_73_tests),
    };
}

} // namespace TestsArrayInPlace
