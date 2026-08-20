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
        return -1;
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
