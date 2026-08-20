// Exercise 153-1  --  what "rotated" looks like, found the slow way
//
// A sorted array that has been rotated looks like two ascending runs glued
// together, and every element of the first run is larger than every element of
// the second:
//
//     4 5 6 7 | 0 1 2
//             ^ the one place where a[i-1] > a[i]
//
// That single descent is the "drop point", and the element right after it is
// the minimum. When the rotation happens to be a full turn the array is plainly
// ascending, there is no drop at all, and the minimum is a[0].
//
// This exercise finds it by scanning, which is O(n). The real problem demands
// O(log n), so the scan is only here to pin down what you are looking for --
// and it doubles as a slow reference you can compare against later.
//
// TIPS
//   for (int i = 1; i < (int)a.size(); ++i) { ... }   walk the pairs (i-1, i)
//   a[i - 1] > a[i]                                   the descent test
//   Cast size() to int once, as above, or the comparison warns about signs.

#include "check.h"

// Task: index of the first element that is smaller than its predecessor.
// Return 0 when the array never descends (already sorted, or one element).
//   dropIndex({4, 5, 6, 7, 0, 1, 2}) -> 4
//   dropIndex({11, 13, 15, 17})      -> 0
//   dropIndex({2, 1})                -> 1
int dropIndex(const vector<int>& a) {
    // TODO: scan the neighbouring pairs
    // >>>
    for (int i = 1; i < (int)a.size(); ++i) {
        if (a[i - 1] > a[i]) return i;
    }
    return 0;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(dropIndex(vector<int>({4, 5, 6, 7, 0, 1, 2})), 4);
    EXPECT_EQ(dropIndex(vector<int>({3, 4, 5, 1, 2})), 3);
    EXPECT_EQ(dropIndex(vector<int>({11, 13, 15, 17})), 0);
    EXPECT_EQ(dropIndex(vector<int>({2, 1})), 1);
    EXPECT_EQ(dropIndex(vector<int>({1, 2})), 0);
    EXPECT_EQ(dropIndex(vector<int>({5})), 0);
    EXPECT_EQ(dropIndex(vector<int>({2, 3, 4, 5, 1})), 4);
    CHECK_REPORT();
}
