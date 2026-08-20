// 31. Next Permutation
// https://leetcode.com/problems/next-permutation/
//
// Fill in the method body, run `.\tools\run.ps1 31 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// This one returns void: it must edit `nums` itself. Every check below builds a
// FRESH vector first, because the previous call has already changed the old one.

#include "check.h"

class Solution {
public:
    void nextPermutation(vector<int>& nums) {
        // TODO: pivot (ex1), successor (ex2), swap and reverse the suffix (ex3)
        // >>>
        int n = (int)nums.size();
        int pivot = -1;
        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] < nums[i + 1]) {
                pivot = i;
                break;
            }
        }
        if (pivot >= 0) {
            for (int j = n - 1; j > pivot; --j) {
                if (nums[j] > nums[pivot]) {
                    swap(nums[pivot], nums[j]);
                    break;
                }
            }
        }
        reverse(nums.begin() + pivot + 1, nums.end());
        // <<<
        // STUB: return;
    }
};

int main() {
    Solution s;

    vector<int> a = {1, 2, 3};
    s.nextPermutation(a);
    EXPECT_EQ(a, vector<int>({1, 3, 2}));

    vector<int> b = {3, 2, 1};
    s.nextPermutation(b);
    EXPECT_EQ(b, vector<int>({1, 2, 3}));

    vector<int> c = {1, 1, 5};
    s.nextPermutation(c);
    EXPECT_EQ(c, vector<int>({1, 5, 1}));

    vector<int> e = {1, 3, 2};
    s.nextPermutation(e);
    EXPECT_EQ(e, vector<int>({2, 1, 3}));

    vector<int> f = {2, 3, 1};
    s.nextPermutation(f);
    EXPECT_EQ(f, vector<int>({3, 1, 2}));

    vector<int> g = {1, 5, 1};
    s.nextPermutation(g);
    EXPECT_EQ(g, vector<int>({5, 1, 1}));

    vector<int> h = {2, 2, 7, 5, 4, 3, 2, 2, 1};
    s.nextPermutation(h);
    EXPECT_EQ(h, vector<int>({2, 3, 1, 2, 2, 2, 4, 5, 7}));

    vector<int> k = {1};
    s.nextPermutation(k);
    EXPECT_EQ(k, vector<int>({1}));

    CHECK_REPORT();
}
