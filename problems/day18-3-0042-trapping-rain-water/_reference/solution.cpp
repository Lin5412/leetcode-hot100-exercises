// 42. Trapping Rain Water
// https://leetcode.com/problems/trapping-rain-water/
//
// Fill in the method body, run `.\tools\run.ps1 42 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    int trap(vector<int>& height) {
        // TODO: build exercise 3's two arrays over height, then add up exercise 2's
        // per-column water
        // >>>
        int n = (int)height.size();
        if (n == 0) return 0;
        vector<int> leftMax(n), rightMax(n);
        leftMax[0] = height[0];
        for (int i = 1; i < n; ++i) leftMax[i] = max(leftMax[i - 1], height[i]);
        rightMax[n - 1] = height[n - 1];
        for (int i = n - 2; i >= 0; --i) {
            rightMax[i] = max(rightMax[i + 1], height[i]);
        }
        int total = 0;
        for (int i = 0; i < n; ++i) {
            total += min(leftMax[i], rightMax[i]) - height[i];
        }
        return total;
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;
    vector<int> a = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};
    EXPECT_EQ(s.trap(a), 6);
    vector<int> b = {4, 2, 0, 3, 2, 5};
    EXPECT_EQ(s.trap(b), 9);
    vector<int> c = {1, 2, 3, 4};
    EXPECT_EQ(s.trap(c), 0);
    vector<int> d = {4, 3, 2, 1};
    EXPECT_EQ(s.trap(d), 0);
    vector<int> e = {5};
    EXPECT_EQ(s.trap(e), 0);
    vector<int> f = {2, 0, 2};
    EXPECT_EQ(s.trap(f), 2);
    vector<int> g = {5, 0, 0, 0, 5};
    EXPECT_EQ(s.trap(g), 15);
    CHECK_REPORT();
}
