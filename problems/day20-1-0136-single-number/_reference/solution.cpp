// 136. Single Number
// https://leetcode.com/problems/single-number/
//
// Fill in the method body, run `.\tools\run.ps1 136 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// This is exercise 1 task 1 applied to the right array. The point of the problem is
// noticing that it is.

#include "check.h"

class Solution {
public:
    int singleNumber(vector<int>& nums) {
        // TODO: the paired values cancel each other out
        // >>>
        int acc = 0;
        for (int x : nums) acc ^= x;
        return acc;
        // <<<
        // STUB: return 0;
    }
};

int main() {
    Solution s;

    vector<int> a = {4, 1, 2, 1, 2};
    EXPECT_EQ(s.singleNumber(a), 4);

    vector<int> b = {2, 2, 1};
    EXPECT_EQ(s.singleNumber(b), 1);

    vector<int> c = {1};
    EXPECT_EQ(s.singleNumber(c), 1);

    vector<int> d = {-3, 5, -3};
    EXPECT_EQ(s.singleNumber(d), 5);

    vector<int> e = {7, -1, 7, 4, 4};
    EXPECT_EQ(s.singleNumber(e), -1);

    CHECK_REPORT();
}
