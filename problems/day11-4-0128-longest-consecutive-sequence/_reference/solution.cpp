// 128. Longest Consecutive Sequence
// https://leetcode.com/problems/longest-consecutive-sequence/
//
// Fill in the method body, run `.\tools\run.ps1 128 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        // TODO: exercise 2 says which values are worth counting from, exercise 3 counts
        // one run. Build the set ONCE, outside both loops.
        // >>>
        unordered_set<int> seen(nums.begin(), nums.end());
        int best = 0;
        for (int x : seen) {
            if (seen.count(x - 1) > 0) continue;
            int len = 0;
            int cur = x;
            while (seen.count(cur) > 0) {
                ++len;
                ++cur;
            }
            best = max(best, len);
        }
        return best;
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;
    vector<int> a = {100, 4, 200, 1, 3, 2};
    vector<int> b = {0, 3, 7, 2, 5, 8, 4, 6, 0, 1};
    vector<int> c = {1, 0, 1, 2};
    vector<int> d;
    vector<int> e = {9};
    EXPECT_EQ(s.longestConsecutive(a), 4);
    EXPECT_EQ(s.longestConsecutive(b), 9);
    EXPECT_EQ(s.longestConsecutive(c), 3);
    EXPECT_EQ(s.longestConsecutive(d), 0);
    EXPECT_EQ(s.longestConsecutive(e), 1);
    CHECK_REPORT();
}
