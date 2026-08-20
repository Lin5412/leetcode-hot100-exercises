// Exercise 438-2  --  a window of FIXED length
//
// The windows in #3 and #76 grew and shrank on a condition. This one never changes size:
// it is always exactly k wide, so there is no inner while loop at all. Walking
// the right end forward by one costs two updates:
//
//     add nums[i]            the element that just entered on the right
//     remove nums[i - k]     the element that just fell off on the left
//
// and a window is complete for the first time at i == k - 1, so the answer has
// exactly n - k + 1 entries. Both index expressions are worth getting right on
// this small task before you use them on letter counts.
//
// TIPS
//   vector<int> res;               res.push_back(x);
//   int n = (int)nums.size();      cast once, then compare ints with ints
//   total += nums[i];              total -= nums[i - k];
//   if (i >= k - 1) ...            the window is full from here on
//   Guard k > n first: there is no window at all, return an empty vector.

#include "check.h"

// Task: the sum of every window of length k, left to right.
//   windowSums({1, 2, 3, 4, 5}, 3) -> [6, 9, 12]
//   windowSums({1, 2, 3, 4, 5}, 1) -> [1, 2, 3, 4, 5]
//   windowSums({1, 2}, 5)          -> []
vector<int> windowSums(const vector<int>& nums, int k) {
    // TODO: one pass, adding the entering element and subtracting the leaving one
    // >>>
    vector<int> res;
    int n = (int)nums.size();
    if (k > n) return res;
    int total = 0;
    for (int i = 0; i < n; ++i) {
        total += nums[i];
        if (i >= k) total -= nums[i - k];
        if (i >= k - 1) res.push_back(total);
    }
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(windowSums(vector<int>({1, 2, 3, 4, 5}), 3), vector<int>({6, 9, 12}));
    EXPECT_EQ(windowSums(vector<int>({1, 2, 3, 4, 5}), 1), vector<int>({1, 2, 3, 4, 5}));
    EXPECT_EQ(windowSums(vector<int>({1, 2, 3, 4, 5}), 5), vector<int>({15}));
    EXPECT_EQ(windowSums(vector<int>({4, -1, 0, 6}), 2), vector<int>({3, -1, 6}));
    EXPECT_EQ(windowSums(vector<int>({1, 2}), 5), vector<int>({}));
    CHECK_REPORT();
}
