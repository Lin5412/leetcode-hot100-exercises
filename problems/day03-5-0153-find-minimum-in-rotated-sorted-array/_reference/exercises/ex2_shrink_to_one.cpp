// Exercise 153-2  --  the half-open binary search that shrinks onto an answer
//
// There are two binary search shapes, and this problem needs the second one.
//
//   A. "is it here?"        lo = 0, hi = n - 1, while (lo <= hi),
//                           hi = mid - 1 / lo = mid + 1, return -1 if not found
//   B. "where is the boundary?"
//                           lo = 0, hi = n, while (lo < hi),
//                           hi = mid     / lo = mid + 1, return lo
//
// Shape B never discards the candidate it is standing on: when mid still could
// be the answer you write hi = mid, not hi = mid - 1. The interval is [lo, hi)
// -- hi is one past the last candidate -- so it starts at n, not n - 1, and the
// loop stops when lo == hi, i.e. exactly one candidate is left. There is no
// "not found" branch: the returned position always exists.
//
// The reason it terminates: mid is rounded down, so mid < hi always holds, so
// hi = mid strictly shrinks the interval.
//
// TIPS
//   int lo = 0, hi = (int)a.size();      note: size(), NOT size() - 1
//   while (lo < hi) { ... }              strictly less than, not <=
//   int mid = lo + (hi - lo) / 2;
//   return lo;                           after the loop lo == hi
//
// This routine is what the standard library calls lower_bound. Writing it by
// hand once is worth more than knowing the name.

#include "check.h"

// Task: the first index i with a[i] >= target, in a sorted vector a.
// If every element is smaller than target the answer is a.size(), the position
// just past the end -- which is what the template returns on its own.
//   firstAtLeast({1, 3, 5, 7, 9}, 5)  -> 2
//   firstAtLeast({1, 3, 5, 7, 9}, 4)  -> 2      (5 is the first one >= 4)
//   firstAtLeast({1, 3, 5, 7, 9}, 10) -> 5
int firstAtLeast(const vector<int>& a, int target) {
    // TODO: shape B above
    // >>>
    int lo = 0, hi = (int)a.size();
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < target) lo = mid + 1;
        else hi = mid;
    }
    return lo;
    // <<<
    // STUB: return -1;
}

int main() {
    vector<int> a = {1, 3, 5, 7, 9};
    EXPECT_EQ(firstAtLeast(a, 1), 0);
    EXPECT_EQ(firstAtLeast(a, 0), 0);
    EXPECT_EQ(firstAtLeast(a, 4), 2);
    EXPECT_EQ(firstAtLeast(a, 5), 2);
    EXPECT_EQ(firstAtLeast(a, 9), 4);
    EXPECT_EQ(firstAtLeast(a, 10), 5);
    EXPECT_EQ(firstAtLeast(vector<int>({}), 3), 0);
    EXPECT_EQ(firstAtLeast(vector<int>({2, 2, 2}), 2), 0);
    CHECK_REPORT();
}
