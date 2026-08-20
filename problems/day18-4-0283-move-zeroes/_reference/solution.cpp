// 283. Move Zeroes
// https://leetcode.com/problems/move-zeroes/
//
// Fill in the method body, run `.\tools\run.ps1 283 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// This one returns void: the answer is the state of `nums` after the call, so
// the assertions below check the vector, not a return value.

#include "check.h"

class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        // TODO: exercise 2 to pack the non-zeros forward, then exercise 3 to zero the
        // rest of the array
        // >>>
        int write = 0;
        for (int read = 0; read < (int)nums.size(); ++read) {
            if (nums[read] != 0) {
                nums[write] = nums[read];
                ++write;
            }
        }
        for (int i = write; i < (int)nums.size(); ++i) nums[i] = 0;
        // <<<
        // STUB: (void)nums;
    }
};

int main() {
    Solution s;
    vector<int> a = {0, 1, 0, 3, 12};
    s.moveZeroes(a);
    EXPECT_EQ(a, vector<int>({1, 3, 12, 0, 0}));

    vector<int> b = {0};
    s.moveZeroes(b);
    EXPECT_EQ(b, vector<int>({0}));

    vector<int> c = {1, 2, 3};
    s.moveZeroes(c);
    EXPECT_EQ(c, vector<int>({1, 2, 3}));

    vector<int> d = {0, 0, 0};
    s.moveZeroes(d);
    EXPECT_EQ(d, vector<int>({0, 0, 0}));

    vector<int> e = {4, 0, 0, 5, 0, 6};
    s.moveZeroes(e);
    EXPECT_EQ(e, vector<int>({4, 5, 6, 0, 0, 0}));

    vector<int> f = {0, -1};
    s.moveZeroes(f);
    EXPECT_EQ(f, vector<int>({-1, 0}));
    CHECK_REPORT();
}
