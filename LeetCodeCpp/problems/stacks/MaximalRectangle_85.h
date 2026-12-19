#pragma once
#include <vector>

class MaximalRectangle_85 {
public:
    int maximalRectangle(std::vector<std::vector<char>>& matrix);
private:
    int largestRectangleArea(const std::vector<int>& heights);
};
