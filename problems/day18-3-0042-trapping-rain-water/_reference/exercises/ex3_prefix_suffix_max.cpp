// Exercise 42-3  --  computing every prefix maximum in one pass
//
// Calling exercise 1 for every column costs O(n) each time, O(n^2) in total, and
// re-derives almost the same answer n times. But the tallest bar in [0, i] is
// just the tallest bar in [0, i-1] compared against v[i]:
//
//       left[0] = v[0]
//       left[i] = max(left[i - 1], v[i])
//
// One pass, O(n). The mirror image, scanning from the right, gives the tallest
// bar in [i, n-1]. Both arrays include position i itself, which is the
// convention exercise 2's formula expects.
//
// TIPS
//   vector<int> res(n);                  n elements, all 0, ready to be indexed
//   for (int i = 1; i < n; ++i)          forward, skipping the seeded slot 0
//   for (int i = n - 2; i >= 0; --i)     backward, skipping the seeded slot n-1
//   A backward loop counter MUST be a signed int. With size_t, `i >= 0` is
//   always true and the loop wraps around to a huge number instead of ending.
//   Guard the empty input: with n == 0 there is no v[0] to seed from.

#include "check.h"

// Task 1: res[i] = the largest value in v[0 .. i].
//   prefixMax({0, 1, 0, 2}) -> [0, 1, 1, 2]
//   prefixMax({})           -> []
vector<int> prefixMax(const vector<int>& v) {
    // TODO: seed res[0], then one forward pass
    // >>>
    int n = (int)v.size();
    if (n == 0) return {};
    vector<int> res(n);
    res[0] = v[0];
    for (int i = 1; i < n; ++i) res[i] = max(res[i - 1], v[i]);
    return res;
    // <<<
    // STUB: return {};
}

// Task 2: res[i] = the largest value in v[i .. n-1].
//   suffixMax({0, 1, 0, 2}) -> [2, 2, 2, 2]
//   suffixMax({3, 1, 0})    -> [3, 1, 0]
vector<int> suffixMax(const vector<int>& v) {
    // TODO: seed res[n - 1], then one backward pass
    // >>>
    int n = (int)v.size();
    if (n == 0) return {};
    vector<int> res(n);
    res[n - 1] = v[n - 1];
    for (int i = n - 2; i >= 0; --i) res[i] = max(res[i + 1], v[i]);
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(prefixMax(vector<int>({0, 1, 0, 2})), vector<int>({0, 1, 1, 2}));
    EXPECT_EQ(prefixMax(vector<int>({4, 2, 0, 3, 2, 5})),
              vector<int>({4, 4, 4, 4, 4, 5}));
    EXPECT_EQ(prefixMax(vector<int>({7})), vector<int>({7}));
    EXPECT_EQ(prefixMax(vector<int>({})), vector<int>({}));
    EXPECT_EQ(suffixMax(vector<int>({0, 1, 0, 2})), vector<int>({2, 2, 2, 2}));
    EXPECT_EQ(suffixMax(vector<int>({3, 1, 0})), vector<int>({3, 1, 0}));
    EXPECT_EQ(suffixMax(vector<int>({4, 2, 0, 3, 2, 5})),
              vector<int>({5, 5, 5, 5, 5, 5}));
    EXPECT_EQ(suffixMax(vector<int>({})), vector<int>({}));
    CHECK_REPORT();
}
