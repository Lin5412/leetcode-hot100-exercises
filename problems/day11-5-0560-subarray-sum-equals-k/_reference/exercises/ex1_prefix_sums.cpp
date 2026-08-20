// Exercise 560-1  --  prefix sums
//
// TIPS
//   vector<int> pre(n + 1, 0);      n+1 ints, every one initialised to 0
//   pre[i + 1] = pre[i] + nums[i];
//   (int)nums.size()                size() is unsigned; cast before comparing with an int
//
// The array is one slot LONGER than nums on purpose. With pre[0] = 0 and
// pre[i] = nums[0] + ... + nums[i-1], the sum of nums[i..j] (both ends included)
// is exactly pre[j + 1] - pre[i], with no special case for i == 0.
//
// Sizes here are tiny, but even at the real limits (2*10^4 values of at most 1000)
// a prefix sum stays under 2*10^7, so plain int is safe for this problem.

#include "check.h"

// Task 1: return the prefix sum array of nums.
//   prefixSums({1, 2, 3}) -> [0, 1, 3, 6]
//   prefixSums({})        -> [0]        <-- length 1, not 0
vector<int> prefixSums(const vector<int>& nums) {
    // TODO: build a vector of size nums.size() + 1 whose first entry is 0
    // >>>
    vector<int> pre(nums.size() + 1, 0);
    for (int i = 0; i < (int)nums.size(); ++i) pre[i + 1] = pre[i] + nums[i];
    return pre;
    // <<<
    // STUB: return {};
}

// Task 2: the sum of nums[i..j], both ends included, read off a prefix array.
// pre is the array Task 1 builds, so pre[0] == 0.
//   pre = [0, 1, 3, 6]  (from nums = [1, 2, 3])
//   rangeSum(pre, 0, 2) -> 6      1 + 2 + 3
//   rangeSum(pre, 1, 1) -> 2      just nums[1]
int rangeSum(const vector<int>& pre, int i, int j) {
    // TODO: one subtraction, no loop
    // >>>
    return pre[j + 1] - pre[i];
    // <<<
    // STUB: return 0;
}

int main() {
    vector<int> a({1, 2, 3});
    EXPECT_EQ(prefixSums(a), vector<int>({0, 1, 3, 6}));
    vector<int> b({-1, 5, 0, 2});
    EXPECT_EQ(prefixSums(b), vector<int>({0, -1, 4, 4, 6}));
    EXPECT_EQ(prefixSums(vector<int>({})), vector<int>({0}));

    vector<int> pre({0, 1, 3, 6});
    EXPECT_EQ(rangeSum(pre, 0, 2), 6);
    EXPECT_EQ(rangeSum(pre, 1, 1), 2);
    EXPECT_EQ(rangeSum(pre, 1, 2), 5);
    CHECK_REPORT();
}
