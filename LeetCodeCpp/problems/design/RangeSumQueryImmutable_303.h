#pragma once
#include <vector>

class NumArray {
public:
    explicit NumArray(const std::vector<int>& nums);
    int sumRange(int left, int right) const;

private:
    std::vector<int> prefix;
};
