// 238. Product of Array Except Self
// https://leetcode.com/problems/product-of-array-except-self/
//
// Fill in the method body, run `.\tools\run.ps1 238 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        // TODO: answer[i] = prefix product of i  *  suffix product of i
        // >>>
        int n = (int)nums.size();
        vector<int> res(n, 1);
        int run = 1;
        for (int i = 0; i < n; ++i) {
            res[i] = run;
            run *= nums[i];
        }
        run = 1;
        for (int i = n - 1; i >= 0; --i) {
            res[i] *= run;
            run *= nums[i];
        }
        return res;
        // <<<
        // STUB: return {};
    }
};

int main() {
    Solution s;
    // The LeetCode signature takes `vector<int>&`, a non-const reference, so every
    // argument has to be a named variable: a temporary cannot bind to it.
    vector<int> a = {1, 2, 3, 4};
    EXPECT_EQ(s.productExceptSelf(a), vector<int>({24, 12, 8, 6}));
    vector<int> b = {-1, 1, 0, -3, 3};
    EXPECT_EQ(s.productExceptSelf(b), vector<int>({0, 0, 9, 0, 0}));
    vector<int> c = {2, 3};
    EXPECT_EQ(s.productExceptSelf(c), vector<int>({3, 2}));
    vector<int> d = {0, 0};
    EXPECT_EQ(s.productExceptSelf(d), vector<int>({0, 0}));
    vector<int> e = {1, 0, 3, 4};
    EXPECT_EQ(s.productExceptSelf(e), vector<int>({0, 12, 0, 0}));
    vector<int> f = {-2, -3, 5};
    EXPECT_EQ(s.productExceptSelf(f), vector<int>({-15, -10, 6}));
    CHECK_REPORT();
}
