// Exercise 33-2  --  the two predicates that steer the search
//
// Cut a rotated array at mid. At least one of the two halves [lo, mid] and
// [mid, hi] contains no rotation point, i.e. is plainly ascending -- the break
// can only be on one side. So at every step:
//
//   1. work out WHICH half is sorted;
//   2. inside a sorted half you know its exact value range, so you can test in
//      O(1) whether target could be there;
//   3. if it could, search that half, otherwise search the other one.
//
// This exercise is just the two tests. The loop that uses them is the real problem.
//
// TIPS
//   Task 1 is one comparison of two array elements, task 2 is one comparison
//   chained with &&:
//       return a <= b;
//       return low <= target && target <= high;
//   Both halves include mid, so [lo, mid] being sorted means nums[lo] <= nums[mid].
//   With distinct values `<` and `<=` behave the same when lo != mid; use <= so
//   that lo == mid (a one-element half) also counts as sorted.
//   Check the polarity of what you return. If every assertion fails and each
//   failure is exactly the opposite of what was expected, you returned the
//   negation, not a wrong condition.

#include "check.h"

// Task 1: is the half [lo, mid] free of the rotation break, i.e. ascending?
//   leftHalfSorted({4, 5, 6, 7, 0, 1, 2}, 0, 3) -> true    (4 5 6 7)
//   leftHalfSorted({4, 5, 6, 7, 0, 1, 2}, 0, 5) -> false   (4 5 6 7 0 1)
bool leftHalfSorted(const vector<int>& nums, int lo, int mid) {
    // TODO: one comparison
    // >>>
    return nums[lo] <= nums[mid];
    // <<<
    // STUB: return false;
}

// Task 2: does target lie inside the closed value range [low, high]?
//   inClosedRange(5, 4, 7) -> true
//   inClosedRange(0, 4, 7) -> false
bool inClosedRange(int target, int low, int high) {
    // TODO: one chained comparison
    // >>>
    return low <= target && target <= high;
    // <<<
    // STUB: return false;
}

int main() {
    vector<int> nums = {4, 5, 6, 7, 0, 1, 2};
    EXPECT_TRUE(leftHalfSorted(nums, 0, 0));
    EXPECT_TRUE(leftHalfSorted(nums, 0, 3));
    EXPECT_FALSE(leftHalfSorted(nums, 0, 4));
    EXPECT_FALSE(leftHalfSorted(nums, 0, 5));
    EXPECT_TRUE(leftHalfSorted(nums, 4, 6));
    EXPECT_TRUE(leftHalfSorted(nums, 3, 3));
    EXPECT_TRUE(inClosedRange(5, 4, 7));
    EXPECT_TRUE(inClosedRange(4, 4, 7));
    EXPECT_TRUE(inClosedRange(7, 4, 7));
    EXPECT_FALSE(inClosedRange(0, 4, 7));
    EXPECT_FALSE(inClosedRange(8, 4, 7));
    CHECK_REPORT();
}
