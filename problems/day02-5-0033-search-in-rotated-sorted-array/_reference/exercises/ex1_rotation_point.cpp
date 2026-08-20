// Exercise 33-1  --  find the rotation point of a rotated sorted array
//
// [0,1,2,4,5,6,7] rotated left by 3 becomes [4,5,6,7,0,1,2]. The array is now
// two ascending runs stuck together, and the smallest element is exactly where
// the second run begins. Finding that index is the cleanest way to see the
// structure you will use in the real problem.
//
// The comparison to make is nums[mid] against nums[hi], the RIGHT end:
//   - nums[mid] > nums[hi]  ->  mid is still in the first (high) run, so the
//                               minimum is strictly to the right: lo = mid + 1
//   - otherwise             ->  mid is in the second (low) run, or the array
//                               piece is already sorted, so mid itself might be
//                               the minimum: hi = mid
//
//   lo = 0, hi = n - 1
//   while lo < hi:
//       mid = lo + (hi - lo) / 2
//       if nums[mid] > nums[hi]: lo = mid + 1
//       else:                    hi = mid
//   return lo
//
// Comparing against nums[lo] instead does NOT work directly, because a sorted
// (zero-rotation) array satisfies nums[mid] >= nums[lo] too. Comparing against
// the right end has no such blind spot.
//
// TIPS
//   int lo = 0, hi = (int)nums.size() - 1;
//   int mid = lo + (hi - lo) / 2;
//   The loop condition is `lo < hi`, not `lo <= hi`: the range shrinks to one
//   element and that element is the answer, so there is no "not found" case.
//   nums is never empty here. Values are distinct.

#include "check.h"

// Task: index of the smallest element of a rotated sorted array of distinct
// values. A zero-rotation (already sorted) array must give 0.
//   minIndex({4, 5, 6, 7, 0, 1, 2}) -> 4
//   minIndex({1, 2, 3})             -> 0
int minIndex(const vector<int>& nums) {
    // TODO: run the loop above
    // >>>
    int lo = 0, hi = (int)nums.size() - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] > nums[hi]) lo = mid + 1;
        else hi = mid;
    }
    return lo;
    // <<<
    // STUB: return 0;
}

int main() {
    EXPECT_EQ(minIndex(vector<int>({4, 5, 6, 7, 0, 1, 2})), 4);
    EXPECT_EQ(minIndex(vector<int>({1})), 0);
    EXPECT_EQ(minIndex(vector<int>({1, 2, 3})), 0);
    EXPECT_EQ(minIndex(vector<int>({3, 1, 2})), 1);
    EXPECT_EQ(minIndex(vector<int>({2, 3, 1})), 2);
    EXPECT_EQ(minIndex(vector<int>({5, 1})), 1);
    EXPECT_EQ(minIndex(vector<int>({1, 5})), 0);
    EXPECT_EQ(minIndex(vector<int>({30, 40, 50, 10, 20})), 3);
    CHECK_REPORT();
}
