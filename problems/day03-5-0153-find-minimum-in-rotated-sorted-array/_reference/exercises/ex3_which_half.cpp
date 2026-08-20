// Exercise 153-3  --  which half still holds the minimum?
//
// Suppose you know the minimum of a rotated sorted array lies somewhere in
// nums[lo..hi], and you look at nums[mid]. One comparison decides the half:
//
//     nums[mid] > nums[hi]   ->  mid sits in the FIRST (high) run, the wrap
//                                point is still ahead: the minimum is in
//                                nums[mid+1 .. hi]
//     nums[mid] <= nums[hi]  ->  mid and hi are already in the same ascending
//                                run, so nothing after mid can beat it: the
//                                minimum is in nums[lo .. mid]
//
// Compare against nums[hi], not nums[lo]. With nums[lo] the two cases
// "not rotated at all" and "rotated a lot" become indistinguishable and you
// need extra special cases; against nums[hi] the single test above is complete.
// Values are unique here, so <= and < behave the same way.
//
// TIPS
//   The body is one line: return nums[mid] > nums[hi];
//   The work is convincing yourself WHY, on the four cases in main() below.
//   Trace them by hand before you write anything.

#include "check.h"

// Task: given that the minimum of the rotated array nums lies inside
// nums[lo..hi], is it in the right half nums[mid+1..hi]?
//   nums = {4, 5, 6, 7, 0, 1, 2}, lo = 0, mid = 3, hi = 6 -> true  (min at 4)
//   nums = {4, 5, 6, 7, 0, 1, 2}, lo = 4, mid = 5, hi = 6 -> false (min at 4)
bool minInRightHalf(const vector<int>& nums, int mid, int hi) {
    // TODO: one comparison
    // >>>
    return nums[mid] > nums[hi];
    // <<<
    // STUB: return true;
}

int main() {
    vector<int> rotated = {4, 5, 6, 7, 0, 1, 2};
    EXPECT_TRUE(minInRightHalf(rotated, 3, 6));
    EXPECT_FALSE(minInRightHalf(rotated, 5, 6));
    EXPECT_TRUE(minInRightHalf(rotated, 0, 6));
    EXPECT_FALSE(minInRightHalf(rotated, 4, 5));

    vector<int> sorted = {11, 13, 15, 17};
    EXPECT_FALSE(minInRightHalf(sorted, 1, 3));
    EXPECT_FALSE(minInRightHalf(sorted, 0, 3));

    vector<int> small = {3, 4, 5, 1, 2};
    EXPECT_TRUE(minInRightHalf(small, 2, 4));
    EXPECT_FALSE(minInRightHalf(small, 3, 4));
    EXPECT_FALSE(minInRightHalf(small, 3, 3));
    CHECK_REPORT();
}
