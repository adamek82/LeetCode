#pragma once
#include <vector>
#include <string>

class GenerateParentheses_22 {
public:
    std::vector<std::string> generateParenthesis(int n);

private:
    static void dfs(int openLeft, int closeLeft,
                    std::string& cur, std::vector<std::string>& out);
};
