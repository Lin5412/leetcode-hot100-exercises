// 11. Container With Most Water
// https://leetcode.com/problems/container-with-most-water/
//
// Fill in the method body, run `.\tools\run.ps1 11 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    int maxArea(vector<int>& height) {
        // TODO: exercise 3's walk, measuring exercise 1's area before each move
        // >>>
        int l = 0, r = (int)height.size() - 1;
        int best = 0;
        while (l < r) {
            best = max(best, min(height[l], height[r]) * (r - l));
            if (height[l] <= height[r]) {
                ++l;
            } else {
                --r;
            }
        }
        return best;
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;
    vector<int> a = {1, 8, 6, 2, 5, 4, 8, 3, 7};
    EXPECT_EQ(s.maxArea(a), 49);
    vector<int> b = {1, 1};
    EXPECT_EQ(s.maxArea(b), 1);
    vector<int> c = {4, 3, 2, 1, 4};
    EXPECT_EQ(s.maxArea(c), 16);
    vector<int> d = {1, 2, 1};
    EXPECT_EQ(s.maxArea(d), 2);
    vector<int> e = {0, 0};
    EXPECT_EQ(s.maxArea(e), 0);
    vector<int> f = {2, 3, 4, 5, 18, 17, 6};
    EXPECT_EQ(s.maxArea(f), 17);
    CHECK_REPORT();
}
