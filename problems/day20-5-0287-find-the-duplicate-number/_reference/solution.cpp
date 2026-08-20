// 287. Find the Duplicate Number
// https://leetcode.com/problems/find-the-duplicate-number/
//
// Fill in the method body, run `.\tools\run.ps1 287 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// nums must come out unmodified and the extra space must be constant, so sorting
// it or building a seen-set are both off the table.

#include "check.h"

class Solution {
public:
    int findDuplicate(vector<int>& nums) {
        // TODO: exercise 2 finds a node on the cycle, exercise 3 turns it into the entrance
        // >>>
        int slow = nums[0];
        int fast = nums[nums[0]];
        while (slow != fast) {
            slow = nums[slow];
            fast = nums[nums[fast]];
        }
        slow = 0;
        while (slow != fast) {
            slow = nums[slow];
            fast = nums[fast];
        }
        return slow;
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;
    // The LeetCode signature takes `vector<int>&`, a non-const reference, so every
    // argument has to be a named variable: a temporary cannot bind to it.
    vector<int> a = {1, 3, 4, 2, 2};
    EXPECT_EQ(s.findDuplicate(a), 2);
    vector<int> b = {3, 1, 3, 4, 2};
    EXPECT_EQ(s.findDuplicate(b), 3);
    vector<int> c = {3, 3, 3, 3, 3};
    EXPECT_EQ(s.findDuplicate(c), 3);
    vector<int> d = {1, 1};
    EXPECT_EQ(s.findDuplicate(d), 1);
    vector<int> e = {2, 5, 9, 6, 9, 3, 8, 9, 7, 1};
    EXPECT_EQ(s.findDuplicate(e), 9);
    vector<int> f = {1, 2, 3, 4, 4};
    EXPECT_EQ(s.findDuplicate(f), 4);
    // The array must survive untouched.
    vector<int> g = {1, 3, 4, 2, 2};
    s.findDuplicate(g);
    EXPECT_EQ(g, vector<int>({1, 3, 4, 2, 2}));
    CHECK_REPORT();
}
