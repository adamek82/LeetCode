#pragma once
#include <cstddef>
#include <functional>
#include <initializer_list>
#include <iostream>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace TestUtils {

/* ===========================================================
 * Printing helpers (uniform, compact, copy-paste friendly)
 * =========================================================== */

/// Prints a 1D vector in bracketed form: [a,b,c]
template <typename T>
void printVec(const std::vector<T>& v, std::ostream& os = std::cout)
{
    os << '[';
    for (std::size_t i = 0; i < v.size(); ++i) {
        os << v[i];
        if (i + 1 < v.size()) os << ',';
    }
    os << ']';
}

/// Prints a 1D vector<string> with quotes: ["a","b","c"]
void printQuoted(const std::vector<std::string>& v,
                 std::ostream& os = std::cout);

/// Prints a 2D vector<int> like: [[1,2],[3]]
void printVVInt(const std::vector<std::vector<int>>& vv,
                std::ostream& os = std::cout);

// Pretty-print vector<vector<string>> as [[...],[...]] to the provided stream.
void printVVString(const std::vector<std::vector<std::string>>& vv,
                   std::ostream& os = std::cout);

// --- print a 2D matrix with rows on separate lines ---
template <typename T>
inline void printMatrix(const std::vector<std::vector<T>>& m, std::ostream& os = std::cout)
{
    for (const auto& row : m) printVec(row, os);
}

/* ===========================================================
 * Normalizers (for order-insensitive comparisons)
 * =========================================================== */

/// Sort inner vectors ascending, then sort outer by (size, lexicographic).
/// Use this when each inner vector is a *set/combination* (order inside shouldn't matter).
std::vector<std::vector<int>>
normalizeVV_SizeThenLex(std::vector<std::vector<int>> vv);

std::vector<std::vector<std::string>>
normalizeVVStr_SizeThenLex(std::vector<std::vector<std::string>> vv);

/// Sort the outer list lexicographically; *do not* modify inner order.
/// Use this for permutations: inner order matters, outer order does not.
std::vector<std::vector<int>>
normalizeVV_LexOnly(std::vector<std::vector<int>> vv);

/// Sort a vector<string> lexicographically (order-insensitive string lists).
std::vector<std::string>
normalizeStrings(std::vector<std::string> v);

/* ===========================================================
 * Equality helpers (with/without normalization)
 * =========================================================== */

bool equalVecIntExact(const std::vector<int>& a, const std::vector<int>& b);
bool equalStringsExact(const std::vector<std::string>& a,
                       const std::vector<std::string>& b);

bool equalStringsAnyOrder(std::vector<std::string> a,
                          std::vector<std::string> b);

bool equalVVIntExact(const std::vector<std::vector<int>>& a,
                     const std::vector<std::vector<int>>& b);

bool equalVVIntAnyOrder(std::vector<std::vector<int>> a,
                        std::vector<std::vector<int>> b);

bool equalVVIntPermutations(std::vector<std::vector<int>> a,
                            std::vector<std::vector<int>> b);

/// Compare doubles within epsilon.
bool approxEqual(double a, double b, double eps = 1e-5);

// Returns true if v[0] < v[1] < ... < v[n-1] (strictly increasing).
bool isStrictlyIncreasing(const std::vector<int>& v);

// Returns true if `sub` is a subsequence of `full` (in-order, not necessarily contiguous).
bool isSubsequence(const std::vector<int>& sub, const std::vector<int>& full);

// Returns true if `sub` is a subsequence of `full` (in-order, not necessarily contiguous).
bool isSubsequenceStr(const std::string& sub, const std::string& full);

/* ===========================================================
 * Assert & log shortcuts (print PASS/FAIL + diff on mismatch)
 * =========================================================== */

bool assertApprox(const std::string& label,
                  double expected, double got, double eps = 1e-5);

// Compares only the first k elements of `vec` with `expected` and logs k.
bool assertEqVIntPrefix(const std::string& label,
                        const std::vector<int>& expected,
                        const std::vector<int>& vec, int k);

/* ===========================================================
 * Probability / statistics helpers
 * =========================================================== */

// Returns true if `got` is a permutation of `expected` (multiset equality).
// This is handy for problems where output order may vary but elements must match.
bool isPermutationVecInt(const std::vector<int>& expected,
                         const std::vector<int>& got);

// Pearson chi-square statistic for discrete categories with equal expectation.
// X = sum_i (obs[i] - expectedEach)^2 / expectedEach
double chiSquare(const std::vector<long long>& obs, double expectedEach);

/* ===========================================================
 * Generic assertion core & thin wrappers (inline)
 * =========================================================== */

// Core comparator that normalizes and prints on failure.
template <typename T, typename Normalizer, typename Printer>
inline bool assertEqGeneric(const std::string& label,
                            T expected, T got,
                            Normalizer normalize,
                            Printer print)
{
    expected = normalize(std::move(expected));
    got      = normalize(std::move(got));
    const bool pass = (expected == got);
    std::cout << label << ": " << (pass ? "PASS" : "FAIL") << '\n';
    if (!pass) {
        std::cout << "  Expected: "; print(expected);
        std::cout << "  Got: ";      print(got);
        std::cout << '\n';
    }
    return pass;
}

// No-op normalizer for exact comparisons.
struct NoNormalize {
    template <typename U>
    U operator()(U v) const
    {
        return v;
    }
};

struct PrintScalar {
    template <typename U>
    void operator()(const U& v) const
    {
        std::cout << v;
    }
};

template <typename T>
[[nodiscard]] inline bool assertEqScalar(const std::string& label,
                                         const T& expected,
                                         const T& got)
{
    return assertEqGeneric(label, expected, got, NoNormalize{}, PrintScalar{});
}

// Printers adapted to existing helpers.
struct PrintVecInt {
    void operator()(const std::vector<int>& v) const
    {
        printVec(v);
    }
};
struct PrintVVInt {
    void operator()(const std::vector<std::vector<int>>& vv) const
    {
        printVVInt(vv);
    }
};
struct PrintQuotedStrings {
    void operator()(const std::vector<std::string>& v) const
    {
        printQuoted(v);
    }
};

// ----- Public API: thin wrappers kept as function names used in the runner -----

inline bool assertEqVIntExact(const std::string& label,
                              const std::vector<int>& expected,
                              const std::vector<int>& got)
{
    return assertEqGeneric(label, expected, got, NoNormalize{}, PrintVecInt{});
}

inline bool assertEqVVIntExact(const std::string& label,
                               const std::vector<std::vector<int>>& expected,
                               const std::vector<std::vector<int>>& got)
{
    return assertEqGeneric(label, expected, got, NoNormalize{}, PrintVVInt{});
}

inline bool assertEqVVIntAnyOrder(const std::string& label,
                                  std::vector<std::vector<int>> expected,
                                  std::vector<std::vector<int>> got)
{
    return assertEqGeneric(label, std::move(expected), std::move(got),
                           normalizeVV_SizeThenLex, PrintVVInt{});
}

inline bool assertEqVVIntPermutations(const std::string& label,
                                      std::vector<std::vector<int>> expected,
                                      std::vector<std::vector<int>> got)
{
    return assertEqGeneric(label, std::move(expected), std::move(got),
                           normalizeVV_LexOnly, PrintVVInt{});
}

inline bool assertEqStrings(const std::string& label,
                            const std::vector<std::string>& expected,
                            const std::vector<std::string>& got)
{
    return assertEqGeneric(label, expected, got, NoNormalize{}, PrintQuotedStrings{});
}

inline bool assertEqStringsAnyOrder(const std::string& label,
                                    std::vector<std::string> expected,
                                    std::vector<std::string> got)
{
    return assertEqGeneric(label, std::move(expected), std::move(got),
                           normalizeStrings, PrintQuotedStrings{});
}

// Compare vector<vector<string>> ignoring order of groups and words within groups.
inline bool assertEqVVStrAnyOrder(const std::string& label,
                                  std::vector<std::vector<std::string>> expected,
                                  std::vector<std::vector<std::string>> got)
{
    expected = normalizeVVStr_SizeThenLex(std::move(expected));
    got      = normalizeVVStr_SizeThenLex(std::move(got));

    const bool pass = (expected == got);
    std::cout << label << ": " << (pass ? "PASS" : "FAIL") << '\n';
    if (!pass) {
        std::cout << "  Expected: "; printVVString(expected);
        std::cout << "  Got: ";      printVVString(got);
        std::cout << '\n';
    }
    return pass;
}

bool assertMaxMin(const std::string& label,
                  const std::function<std::string()>& getMax,
                  const std::function<std::string()>& getMin,
                  std::initializer_list<std::string> maxSet,
                  std::initializer_list<std::string> minSet);


// ----- Validators -----

/*
 * Validate k-closest result for 2D points (order agnostic, multiplicities respected).
 *
 * Returns true iff `out`
 *   1) has exactly k points,
 *   2) every point comes from the original `input`,
 *   3) every point’s distance² is ≤ the k-th smallest distance²
 *      found in the entire input set.
 */
bool isValidKClosestPoints(const std::vector<std::vector<int>>& input,
                           int k,
                           const std::vector<std::vector<int>>& out);

/**
 * Validate that 'res' is a correct frequency-sort of 'orig':
 * - Same multiset of characters as 'orig'
 * - Characters appear in contiguous runs (no splitting a char into multiple runs)
 * - Runs are ordered by non-increasing frequency
 */
bool isValidFrequencySort(const std::string& orig, const std::string& res);

// Build a step label like: "<suite> X #Y op("arg")" or "<suite> X #Y op()"
std::string makeStepLabel(const std::string& suite,
                     std::size_t caseIdx,
                     std::size_t stepIdx,
                     const std::string& op,
                     const std::optional<std::string>& arg = std::nullopt);
} // namespace TestUtils
