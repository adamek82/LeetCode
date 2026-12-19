#pragma once
#include <vector>

class CombinationSum_39 {
public:
    std::vector<std::vector<int>> combinationSum(std::vector<int>& candidates, int target);

private:
    static void dfs(int start, int remain, const std::vector<int>& cand,
                    std::vector<int>& cur, std::vector<std::vector<int>>& out);
};
