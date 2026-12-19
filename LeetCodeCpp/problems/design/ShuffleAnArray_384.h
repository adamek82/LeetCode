#pragma once

#include <cstdint>
#include <random>
#include <vector>

/*
 * LeetCode 384 (Shuffle an Array)
 *
 * We keep an interface + two implementations:
 * - ShuffleAnArray_384_FisherYates: unbiased Fisher–Yates / Knuth shuffle
 * - ShuffleAnArray_384_Wrong: classic biased "looks random" shuffle
 *
 * This makes it easy for tests to compare GOOD vs WRONG implementations
 * without defining helper classes inside test functions.
 *
 */
class ShuffleAnArray_384 {
public:
    using Vec = std::vector<int>;

    virtual ~ShuffleAnArray_384() = default;

    virtual Vec reset() = 0;
    virtual Vec shuffle() = 0;
};

class ShuffleAnArray_384_FisherYates final : public ShuffleAnArray_384 {
public:
    explicit ShuffleAnArray_384_FisherYates(const Vec& nums,
                                           std::uint64_t seed = std::random_device{}());

    Vec reset() override;
    Vec shuffle() override;

private:
    Vec original_;
    Vec current_;
    std::mt19937_64 rng_;
};

class ShuffleAnArray_384_Wrong final : public ShuffleAnArray_384 {
public:
    explicit ShuffleAnArray_384_Wrong(const Vec& nums,
                                     std::uint64_t seed = std::random_device{}());

    Vec reset() override;
    Vec shuffle() override;

private:
    Vec original_;
    Vec current_;
    std::mt19937_64 rng_;
};
