#pragma once
#include <vector>

class Permutations_46 {
public:
    std::vector<std::vector<int>> permute(std::vector<int>& nums);

private:
    // Backtracking driver: fixes prefix [0..pos-1], permutes suffix [pos..n-1].
    static void dfsPerm(int pos, std::vector<int>& nums, std::vector<std::vector<int>>& out);
};
