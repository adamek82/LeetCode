#pragma once
#include <vector>
#include <string>
#include <array>
#include <string_view>

class LetterCombinations_17 {
public:
    std::vector<std::string> letterCombinations(std::string digits);

private:
    // Keypad mapping indexed by digit - '0' (0/1 map to empty).
    // `inline` + `constexpr` keeps this a single definition across TUs (C++17+).
    inline static constexpr std::array<std::string_view, 10> KEYS{
        "", "", "abc", "def", "ghi",
        "jkl", "mno", "pqrs", "tuv", "wxyz"
    };

    static void dfs(const std::string& digits, int idx,
                    std::string& path, std::vector<std::string>& out);
};
