// 300. Longest Increasing Subsequence
// https://leetcode.com/problems/longest-increasing-subsequence/
//
// Fill in the method body, run `.\tools\run.ps1 300 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// Exercise 2's cell rule run over every i, with the table starting out all 1 (every
// element is a subsequence of length 1 by itself, which is exactly the base case)
// and the answer tracked as the maximum cell, as in exercise 1.
//
// O(n^2) with n <= 2500 is 6.25e6 comparisons, comfortably inside the limit.
// There is an O(n log n) solution as well; it is in _reference/notes.md, read it
// after this one passes.

#include "check.h"

class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        // TODO: len all 1, cell i scans every j < i, answer is the largest cell
        // >>>
        int n = (int)nums.size();
        if (n == 0) return 0;
        vector<int> len(n, 1);
        int best = 1;
        for (int i = 1; i < n; ++i) {
            for (int j = 0; j < i; ++j) {
                if (nums[j] < nums[i] && len[j] + 1 > len[i]) {
                    len[i] = len[j] + 1;
                }
            }
            best = max(best, len[i]);
        }
        return best;
        // <<<
        // STUB: return 0;
    }
};

int main() {
    Solution s;

    vector<int> a1 = {10, 9, 2, 5, 3, 7, 101, 18};
    EXPECT_EQ(s.lengthOfLIS(a1), 4);

    vector<int> a2 = {0, 1, 0, 3, 2, 3};
    EXPECT_EQ(s.lengthOfLIS(a2), 4);

    vector<int> a3 = {7, 7, 7, 7, 7, 7, 7};
    EXPECT_EQ(s.lengthOfLIS(a3), 1);

    vector<int> a4 = {1};
    EXPECT_EQ(s.lengthOfLIS(a4), 1);

    vector<int> a5 = {5, 4, 3, 2, 1};
    EXPECT_EQ(s.lengthOfLIS(a5), 1);

    vector<int> a6 = {1, 3, 6, 7, 9, 4, 10, 5, 6};
    EXPECT_EQ(s.lengthOfLIS(a6), 6);

    vector<int> a7 = {4, 10, 4, 3, 8, 9};
    EXPECT_EQ(s.lengthOfLIS(a7), 3);
    CHECK_REPORT();
}
