#pragma once

#include <vector>

class Combinations_77 {
public:
    std::vector<std::vector<int>> combinePickNext(int n, int k);
    std::vector<std::vector<int>> combineTakeSkip(int n, int k);

private:
    static void generatePickNext(
        int n,
        int k,
        int start,
        std::vector<int>& current,
        std::vector<std::vector<int>>& result);

    static void generateTakeSkip(
        int value,
        int k,
        std::vector<int>& current,
        std::vector<std::vector<int>>& result);
};
