// 416. Partition Equal Subset Sum
// https://leetcode.com/problems/partition-equal-subset-sum/
//
// Fill in the method body, run `.\tools\run.ps1 416 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    bool canPartition(vector<int>& nums) {
        // TODO: exercise 1 gives the target, exercise 3 gives the per-item update
        // >>>
        int total = 0;
        for (int x : nums) total += x;
        if (total % 2 != 0) return false;
        int target = total / 2;
        vector<bool> can(target + 1, false);
        can[0] = true;
        for (int x : nums) {
            for (int j = target; j >= x; --j) {
                if (can[j - x]) can[j] = true;
            }
        }
        return can[target];
        // <<<
        // STUB: return false;
    }
};

int main() {
    Solution s;
    vector<int> a = {1, 5, 11, 5};
    EXPECT_TRUE(s.canPartition(a));
    vector<int> b = {1, 2, 3, 5};
    EXPECT_FALSE(s.canPartition(b));
    vector<int> c = {1, 1};
    EXPECT_TRUE(s.canPartition(c));
    vector<int> d = {1};
    EXPECT_FALSE(s.canPartition(d));
    vector<int> e = {2, 2, 3, 5};
    EXPECT_FALSE(s.canPartition(e));
    vector<int> f = {3, 3, 3, 4, 5};
    EXPECT_TRUE(s.canPartition(f));
    vector<int> g = {100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100};
    EXPECT_FALSE(s.canPartition(g));
    vector<int> h(200, 100);
    EXPECT_TRUE(s.canPartition(h));
    CHECK_REPORT();
}
