#pragma once
#include <string>
#include <vector>

class LongestCommonPrefix_14 {
public:
    std::string longestCommonPrefix_Horizontal(const std::vector<std::string>& strs) const;
    std::string longestCommonPrefix_Sort(const std::vector<std::string>& strs) const;
    std::string longestCommonPrefix_Vertical(const std::vector<std::string>& strs) const;
};
