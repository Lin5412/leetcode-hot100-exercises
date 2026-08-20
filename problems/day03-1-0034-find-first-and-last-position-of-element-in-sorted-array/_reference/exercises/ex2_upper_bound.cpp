// Exercise 34-2  --  upper bound: the first index whose value is > target
//
// Same loop as exercise 1 with one character changed. Lower bound splits the array
// at "< target | >= target"; upper bound splits it at "<= target | > target".
//
//   lo = 0, hi = n
//   while lo < hi:
//       mid = lo + (hi - lo) / 2
//       if nums[mid] <= target: lo = mid + 1     // <= here, < in exercise 1
//       else:                   hi = mid
//   return lo
//
// Why both: on [5, 7, 7, 8, 8, 10] with target 8, lower bound is 3 and upper
// bound is 5. The target occupies exactly the half-open range [3, 5), so
//   - the number of copies is upperBound - lowerBound  (here 2),
//   - the last copy sits at upperBound - 1             (here 4),
//   - target is absent exactly when the two bounds are equal.
// Those three facts are all of problem 34.
//
// TIPS
//   Copy your exercise 1 body and change `<` to `<=` in the comparison.
//   The <= is against `target`, not against `hi`. Read your own loop back once
//   before running: swapping the two comparisons is the single most common way
//   to get an off-by-one here.

#include "check.h"

// Task: first index i with nums[i] > target, or nums.size() if there is none.
//   upperBound({5, 7, 7, 8, 8, 10}, 8) -> 5
//   upperBound({5, 7, 7, 8, 8, 10}, 6) -> 1
int upperBound(const vector<int>& nums, int target) {
    // TODO: exercise 1 with one comparison changed
    // >>>
    int lo = 0, hi = (int)nums.size();
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] <= target) lo = mid + 1;
        else hi = mid;
    }
    return lo;
    // <<<
    // STUB: return 0;
}

int main() {
    vector<int> nums = {5, 7, 7, 8, 8, 10};
    EXPECT_EQ(upperBound(nums, 4), 0);
    EXPECT_EQ(upperBound(nums, 5), 1);
    EXPECT_EQ(upperBound(nums, 6), 1);
    EXPECT_EQ(upperBound(nums, 7), 3);
    EXPECT_EQ(upperBound(nums, 8), 5);
    EXPECT_EQ(upperBound(nums, 9), 5);
    EXPECT_EQ(upperBound(nums, 10), 6);
    EXPECT_EQ(upperBound(nums, 11), 6);
    EXPECT_EQ(upperBound(vector<int>({}), 0), 0);
    CHECK_REPORT();
}
