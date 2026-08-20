// 189. Rotate Array
// https://leetcode.com/problems/rotate-array/
//
// Fill in the method body, run `.\tools\run.ps1 189 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// This one returns void: the answer is the state of `nums` when you are done.

#include "check.h"

class Solution {
public:
    void rotate(vector<int>& nums, int k) {
        // TODO: reduce k, then three reversals (whole, first k, last n - k)
        // >>>
        int n = (int)nums.size();
        k %= n;
        reverse(nums.begin(), nums.end());
        reverse(nums.begin(), nums.begin() + k);
        reverse(nums.begin() + k, nums.end());
        // <<<
    }
};

int main() {
    Solution s;
    // The LeetCode signature takes `vector<int>&`, a non-const reference, so every
    // argument has to be a named variable: a temporary cannot bind to it. Each
    // assertion rebuilds its input, because the call destroys the previous one.
    vector<int> a = {1, 2, 3, 4, 5, 6, 7};
    s.rotate(a, 3);
    EXPECT_EQ(a, vector<int>({5, 6, 7, 1, 2, 3, 4}));

    vector<int> b = {-1, -100, 3, 99};
    s.rotate(b, 2);
    EXPECT_EQ(b, vector<int>({3, 99, -1, -100}));

    vector<int> c = {1, 2, 3, 4, 5, 6, 7};
    s.rotate(c, 10);
    EXPECT_EQ(c, vector<int>({5, 6, 7, 1, 2, 3, 4}));

    vector<int> d = {1, 2, 3};
    s.rotate(d, 0);
    EXPECT_EQ(d, vector<int>({1, 2, 3}));

    vector<int> e = {1, 2, 3};
    s.rotate(e, 3);
    EXPECT_EQ(e, vector<int>({1, 2, 3}));

    vector<int> f = {7};
    s.rotate(f, 5);
    EXPECT_EQ(f, vector<int>({7}));

    vector<int> g = {1, 2};
    s.rotate(g, 1);
    EXPECT_EQ(g, vector<int>({2, 1}));
    CHECK_REPORT();
}
