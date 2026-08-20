// Exercise 31-3  --  the two edits: swap two slots, then reverse a suffix
//
// After the swap the suffix is still non-increasing, i.e. it is the LARGEST
// arrangement of those numbers. We want the smallest one, so we flip it around.
// Reversing a non-increasing sequence gives a non-decreasing one -- no sort
// needed, which is why this whole problem is O(n).
//
// TIPS
//   swap(a, b);                   from <utility>; exchanges two variables
//   swap(v[i], v[j]);             works on vector elements just as well
//
//   reverse(v.begin(), v.end());              reverse the WHOLE vector
//   reverse(v.begin() + from, v.end());       reverse v[from .. end)
//   `reverse` lives in <algorithm> and takes a HALF-OPEN iterator range: the
//   first iterator is included, the second is not. `v.begin() + from` is
//   iterator arithmetic -- it steps the iterator forward `from` positions, so
//   it points at v[from].
//   `from` must be an int (or cast to one); adding a signed and an unsigned
//   value here is what produces the "comparison of integer expressions of
//   different signedness" family of warnings.
//   from == (int)v.size() is legal: begin()+size() == end(), an empty range,
//   and reverse simply does nothing. You do NOT need a special case for it.

#include "check.h"

// Task 1: return v with positions i and j exchanged.
//   swapTwo({1, 2, 3}, 0, 2) -> {3, 2, 1}
vector<int> swapTwo(vector<int> v, int i, int j) {
    // TODO: one call
    // >>>
    swap(v[i], v[j]);
    return v;
    // <<<
    // STUB: return v;
}

// Task 2: return v with everything from index `from` onwards reversed.
//   reverseSuffix({1, 2, 3, 4}, 2) -> {1, 2, 4, 3}
//   reverseSuffix({1, 2, 3}, 3)    -> {1, 2, 3}
vector<int> reverseSuffix(vector<int> v, int from) {
    // TODO: one call
    // >>>
    reverse(v.begin() + from, v.end());
    return v;
    // <<<
    // STUB: return v;
}

int main() {
    EXPECT_EQ(swapTwo(vector<int>({1, 2, 3}), 0, 2), vector<int>({3, 2, 1}));
    EXPECT_EQ(swapTwo(vector<int>({1, 5, 4, 3}), 0, 3), vector<int>({3, 5, 4, 1}));
    EXPECT_EQ(swapTwo(vector<int>({5}), 0, 0), vector<int>({5}));
    EXPECT_EQ(reverseSuffix(vector<int>({1, 2, 3, 4}), 2), vector<int>({1, 2, 4, 3}));
    EXPECT_EQ(reverseSuffix(vector<int>({1, 2, 3, 4}), 0), vector<int>({4, 3, 2, 1}));
    EXPECT_EQ(reverseSuffix(vector<int>({3, 5, 4, 1}), 1), vector<int>({3, 1, 4, 5}));
    EXPECT_EQ(reverseSuffix(vector<int>({1, 2, 3}), 3), vector<int>({1, 2, 3}));
    CHECK_REPORT();
}
