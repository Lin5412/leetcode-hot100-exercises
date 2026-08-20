// Exercise 300-3  --  reading a real answer, not just a number, out of the table
//
// LeetCode only wants the length, so this step is not needed to pass the
// problem. It is here because it is the sharpest test of whether the state
// actually means what you claim it means -- and because interviewers ask for it.
//
// Given the finished table len[], where len[i] is the length of the longest
// increasing subsequence ending at i:
//
//   1. The answer's last element sits at the index with the largest len value.
//      (That is also how the length itself is read off: the maximum cell, not
//      the last cell.)
//   2. Standing on index i with len[i] == L, the element before it in that
//      subsequence is any index j < i with len[j] == L - 1 and nums[j] < nums[i].
//      Both conditions are needed: equal length alone can pick an element that
//      is too large.
//   3. Repeat until L reaches 1. The elements come out back to front, so reverse
//      the vector at the end.
//
// TIPS
//   int n = (int)nums.size();
//   if (n == 0) return {};
//   int at = 0;
//   for (int i = 1; i < n; ++i) if (len[i] > len[at]) at = i;      first maximum
//   vector<int> out;
//   out.push_back(nums[at]);
//   for (int j = at - 1; j >= 0; --j) { ... }        walking backwards
//   reverse(out.begin(), out.end());                 in place, from <algorithm>
//   return out;
//   Keep the target length in its own int and decrease it by one every time you
//   accept an element; `at` moves to the accepted index at the same time.

#include "check.h"

// Task: rebuild one longest increasing subsequence from nums and its len table.
// When several are possible, this one takes the FIRST index that reaches the
// maximum length, and then the nearest valid predecessor each time.
//   nums = {10, 9, 2, 5, 3, 7, 101, 18}, len = {1, 1, 1, 2, 2, 3, 4, 4}
//     -> [2, 3, 7, 101]
vector<int> rebuild(const vector<int>& nums, const vector<int>& len) {
    // TODO: find the last element, then walk backwards down the len values
    // >>>
    int n = (int)nums.size();
    if (n == 0) return {};
    int at = 0;
    for (int i = 1; i < n; ++i) {
        if (len[i] > len[at]) at = i;
    }
    vector<int> out;
    out.push_back(nums[at]);
    int want = len[at] - 1;
    for (int j = at - 1; j >= 0 && want >= 1; --j) {
        if (len[j] == want && nums[j] < nums[at]) {
            out.push_back(nums[j]);
            at = j;
            --want;
        }
    }
    reverse(out.begin(), out.end());
    return out;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(rebuild(vector<int>({10, 9, 2, 5, 3, 7, 101, 18}),
                      vector<int>({1, 1, 1, 2, 2, 3, 4, 4})),
              vector<int>({2, 3, 7, 101}));
    EXPECT_EQ(rebuild(vector<int>({0, 1, 0, 3, 2, 3}),
                      vector<int>({1, 2, 1, 3, 3, 4})),
              vector<int>({0, 1, 2, 3}));
    EXPECT_EQ(rebuild(vector<int>({7, 7, 7}), vector<int>({1, 1, 1})),
              vector<int>({7}));
    EXPECT_EQ(rebuild(vector<int>({1, 2, 3}), vector<int>({1, 2, 3})),
              vector<int>({1, 2, 3}));
    EXPECT_EQ(rebuild(vector<int>({4, 3, 2, 1}), vector<int>({1, 1, 1, 1})),
              vector<int>({4}));
    EXPECT_EQ(rebuild(vector<int>({}), vector<int>({})), vector<int>({}));
    CHECK_REPORT();
}
