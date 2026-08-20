// Exercise 34-1  --  lower bound: the first index whose value is >= target
//
// Problem 35 searched for one exact position. With duplicates in the array that
// is not enough: [5, 7, 7, 8, 8, 10] contains 8 twice, and "the index of 8" is
// ambiguous. The fix is to stop searching for a value and start searching for a
// BOUNDARY: the first index i with nums[i] >= target. Call it the lower bound.
// If every element is smaller than target, the boundary is n (one past the end).
//
// That answer can be n, which is not a valid index, so the closed-range loop of
// exercise 35-1 cannot express it. Use the half-open template instead:
//
//   lo = 0, hi = n                      // note: n, not n - 1
//   while lo < hi:                      // note: <, not <=
//       mid = lo + (hi - lo) / 2
//       if nums[mid] < target: lo = mid + 1     // mid is too small, drop it
//       else:                  hi = mid         // mid might be the answer, KEEP it
//   return lo
//
// The invariant is "the answer is in [lo, hi]" and the loop ends when the range
// has shrunk to a single point, so there is no `return -1` case at all.
//
// TIPS
//   int lo = 0, hi = (int)nums.size();       the cast matters, size() is unsigned
//   int mid = lo + (hi - lo) / 2;
//   hi = mid;      NOT hi = mid - 1. If you write mid - 1 here you throw away
//                  the very element you were looking for and the loop can also
//                  spin forever. This asymmetry is the whole trick of the
//                  half-open template: one side moves past mid, the other lands on it.
//   The library has this function already (`lower_bound(nums.begin(),
//   nums.end(), target) - nums.begin()`). Write the loop by hand here anyway;
//   notes.md shows the library spelling for later.

#include "check.h"

// Task: first index i with nums[i] >= target, or nums.size() if there is none.
//   lowerBound({5, 7, 7, 8, 8, 10}, 8) -> 3
//   lowerBound({5, 7, 7, 8, 8, 10}, 6) -> 1
//   lowerBound({5, 7, 7, 8, 8, 10}, 11) -> 6
int lowerBound(const vector<int>& nums, int target) {
    // TODO: run the half-open loop above
    // >>>
    int lo = 0, hi = (int)nums.size();
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] < target) lo = mid + 1;
        else hi = mid;
    }
    return lo;
    // <<<
    // STUB: return 0;
}

int main() {
    vector<int> nums = {5, 7, 7, 8, 8, 10};
    EXPECT_EQ(lowerBound(nums, 4), 0);
    EXPECT_EQ(lowerBound(nums, 5), 0);
    EXPECT_EQ(lowerBound(nums, 6), 1);
    EXPECT_EQ(lowerBound(nums, 7), 1);
    EXPECT_EQ(lowerBound(nums, 8), 3);
    EXPECT_EQ(lowerBound(nums, 9), 5);
    EXPECT_EQ(lowerBound(nums, 10), 5);
    EXPECT_EQ(lowerBound(nums, 11), 6);
    EXPECT_EQ(lowerBound(vector<int>({}), 0), 0);
    CHECK_REPORT();
}
