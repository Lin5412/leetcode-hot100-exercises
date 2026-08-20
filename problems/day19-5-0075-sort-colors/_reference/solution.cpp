// 75. Sort Colors
// https://leetcode.com/problems/sort-colors/
//
// Fill in the method body, run `.\tools\run.ps1 75 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// ex1 alone already solves it in two passes; write that first if you want a
// green run early. Then aim at the follow-up: one pass, by running ex2's left
// boundary and ex3's right boundary at the same time (the Dutch national flag
// partition). The reference below is the one-pass version.
//
// This one returns void: it must edit `nums` itself. Every check below builds a
// FRESH vector first, because the previous call has already changed the old one.

#include "check.h"

class Solution {
public:
    void sortColors(vector<int>& nums) {
        // TODO: low boundary for the 0s, high boundary for the 2s, i in between
        // >>>
        int low = 0;
        int i = 0;
        int high = (int)nums.size() - 1;
        while (i <= high) {
            if (nums[i] == 0) {
                swap(nums[i], nums[low]);
                ++low;
                ++i;
            } else if (nums[i] == 2) {
                swap(nums[i], nums[high]);
                --high;
            } else {
                ++i;
            }
        }
        // <<<
        // STUB: return;
    }
};

int main() {
    Solution s;

    vector<int> a = {2, 0, 2, 1, 1, 0};
    s.sortColors(a);
    EXPECT_EQ(a, vector<int>({0, 0, 1, 1, 2, 2}));

    vector<int> b = {2, 0, 1};
    s.sortColors(b);
    EXPECT_EQ(b, vector<int>({0, 1, 2}));

    vector<int> c = {2, 2, 1, 1, 0, 0};
    s.sortColors(c);
    EXPECT_EQ(c, vector<int>({0, 0, 1, 1, 2, 2}));

    vector<int> d = {2, 1, 0};
    s.sortColors(d);
    EXPECT_EQ(d, vector<int>({0, 1, 2}));

    vector<int> e = {1, 2, 0, 2, 0, 1, 2};
    s.sortColors(e);
    EXPECT_EQ(e, vector<int>({0, 0, 1, 1, 2, 2, 2}));

    vector<int> f = {0, 0, 0};
    s.sortColors(f);
    EXPECT_EQ(f, vector<int>({0, 0, 0}));

    vector<int> g = {1};
    s.sortColors(g);
    EXPECT_EQ(g, vector<int>({1}));

    CHECK_REPORT();
}
