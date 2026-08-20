// 121. Best Time to Buy and Sell Stock
// https://leetcode.com/problems/best-time-to-buy-and-sell-stock/
//
// Fill in the method body, run `.\tools\run.ps1 121 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        // TODO: exercise 1 gives the buy price for each sell day, exercise 2 picks the
        // best gap. Two accumulators in a single loop do both at once.
        // >>>
        int lowest = INT_MAX;
        int best = 0;
        for (int p : prices) {
            lowest = min(lowest, p);
            best = max(best, p - lowest);
        }
        return best;
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;
    vector<int> a = {7, 1, 5, 3, 6, 4};
    vector<int> b = {7, 6, 4, 3, 1};
    vector<int> c = {1, 2};
    vector<int> d = {2};
    vector<int> e = {2, 4, 1};
    EXPECT_EQ(s.maxProfit(a), 5);
    EXPECT_EQ(s.maxProfit(b), 0);
    EXPECT_EQ(s.maxProfit(c), 1);
    EXPECT_EQ(s.maxProfit(d), 0);
    EXPECT_EQ(s.maxProfit(e), 2);
    CHECK_REPORT();
}
