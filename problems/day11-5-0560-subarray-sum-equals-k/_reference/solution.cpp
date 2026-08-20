// 560. Subarray Sum Equals K
// https://leetcode.com/problems/subarray-sum-equals-k/
//
// Fill in the method body, run `.\tools\run.ps1 560 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        // TODO: exercise 1 says sum(i..j) == pre[j+1] - pre[i], exercise 3 counts such
        // pairs in one pass. You never need to store the whole prefix array.
        // Do not forget to seed the counter with the empty prefix, pre[0] == 0.
        // >>>
        unordered_map<int, int> seen;
        seen[0] = 1;
        int sum = 0;
        int total = 0;
        for (int x : nums) {
            sum += x;
            if (seen.count(sum - k)) total += seen.at(sum - k);
            ++seen[sum];
        }
        return total;
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;
    vector<int> a({1, 1, 1});
    EXPECT_EQ(s.subarraySum(a, 2), 2);
    vector<int> b({1, 2, 3});
    EXPECT_EQ(s.subarraySum(b, 3), 2);
    vector<int> c({1});
    EXPECT_EQ(s.subarraySum(c, 0), 0);
    vector<int> d({-1, -1, 1});
    EXPECT_EQ(s.subarraySum(d, 0), 1);
    vector<int> e({3, 4, 7, 2, -3, 1, 4, 2});
    EXPECT_EQ(s.subarraySum(e, 7), 4);
    vector<int> f({0, 0, 0});
    EXPECT_EQ(s.subarraySum(f, 0), 6);
    CHECK_REPORT();
}
