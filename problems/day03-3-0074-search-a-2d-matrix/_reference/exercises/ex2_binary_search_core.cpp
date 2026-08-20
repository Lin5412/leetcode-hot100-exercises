// Exercise 74-2  --  the closed-interval binary search loop
//
// The whole template, once:
//
//     int lo = 0, hi = n - 1;              // search inside [lo, hi], both ends included
//     while (lo <= hi) {                   // <= because [lo, lo] is still one candidate
//         int mid = lo + (hi - lo) / 2;
//         if (a[mid] == target) return mid;
//         if (a[mid] < target) lo = mid + 1;   // target is strictly right of mid
//         else                 hi = mid - 1;   // target is strictly left of mid
//     }
//     return -1;                           // lo > hi: the interval is empty
//
// Two habits worth taking from it:
//   - every branch must move lo or hi past mid, otherwise the loop never ends;
//   - write mid as lo + (hi - lo) / 2, not (lo + hi) / 2. The second one
//     overflows int when lo and hi are both around 2 * 10^9. It cannot happen
//     in this problem, but it is free to get right.
//
// TIPS
//   int lo = 0, hi = (int)a.size() - 1;    declare BOTH ints, one statement
//   int mid = lo + (hi - lo) / 2;          overflow-safe midpoint
//   a[mid]                                 element lookup, O(1)
//   Remember the semicolon at the end of every one of these lines.

#include "check.h"

// Task 1: the midpoint of [lo, hi], computed so that it never overflows.
//   midOf(0, 7) -> 3      midOf(4, 5) -> 4      midOf(2000000000, 2100000000) -> 2050000000
int midOf(int lo, int hi) {
    // TODO: the overflow-safe form
    // >>>
    return lo + (hi - lo) / 2;
    // <<<
    // STUB: return 0;
}

// Task 2: index of target in the sorted vector a, or -1 when it is absent.
// Duplicates do not occur here, so any matching index is the right answer.
//   findIndex({1, 3, 5, 7}, 5) -> 2      findIndex({1, 3, 5, 7}, 4) -> -1
int findIndex(const vector<int>& a, int target) {
    // TODO: run the loop above
    // >>>
    int lo = 0, hi = (int)a.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == target) return mid;
        if (a[mid] < target) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(midOf(0, 7), 3);
    EXPECT_EQ(midOf(4, 5), 4);
    EXPECT_EQ(midOf(3, 3), 3);
    EXPECT_EQ(midOf(2000000000, 2100000000), 2050000000);

    vector<int> a = {1, 3, 5, 7, 9, 11};
    EXPECT_EQ(findIndex(a, 1), 0);
    EXPECT_EQ(findIndex(a, 5), 2);
    EXPECT_EQ(findIndex(a, 11), 5);
    EXPECT_EQ(findIndex(a, 4), -1);
    EXPECT_EQ(findIndex(a, 0), -1);
    EXPECT_EQ(findIndex(a, 12), -1);
    EXPECT_EQ(findIndex(vector<int>({42}), 42), 0);
    EXPECT_EQ(findIndex(vector<int>({42}), 7), -1);
    EXPECT_EQ(findIndex(vector<int>({}), 1), -1);
    CHECK_REPORT();
}
