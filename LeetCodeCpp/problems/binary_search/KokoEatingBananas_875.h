#pragma once
#include <vector>

class KokoEatingBananas_875 {
public:
    int minEatingSpeed(std::vector<int>& piles, int h);

private:
    bool canFinish(const std::vector<int>& piles, int h, int k);
};
