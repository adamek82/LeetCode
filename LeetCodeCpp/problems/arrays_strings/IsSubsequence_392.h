#pragma once
#include <cstddef>
#include <string>
#include <array>
#include <vector>

class IsSubsequence_392 {
public:
    IsSubsequence_392() = default;

    void preprocess_PosIndex(const std::string& t);
    void preprocess_NextTable(const std::string& t);

    bool isSubsequence_TwoPointer(const std::string& s, const std::string& t) const;
    bool isSubsequence_PosIndex(const std::string& s) const;
    bool isSubsequence_NextTable(const std::string& s) const;

private:
    static inline int col(char c)
    {
        return c - 'a';
    }

    std::string t_;
    std::array<std::vector<std::size_t>, 26> pos_;
    std::vector<std::array<std::size_t, 26>> nextPos_;

    bool hasPosIndex_  = false;
    bool hasNextTable_ = false;
};
