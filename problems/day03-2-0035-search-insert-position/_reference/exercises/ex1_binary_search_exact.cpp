// Exercise 35-1  --  the binary search loop itself
//
// Every other Binary Search problem is this loop with a different ending, so
// write it until it comes out of your fingers without thinking.
//
// The invariant: if target is in the array at all, its index is inside the
// CLOSED range [lo, hi]. Each step halves that range.
//
//   lo = 0, hi = n - 1
//   while lo <= hi:
//       mid = lo + (hi - lo) / 2
//       if nums[mid] == target: return mid
//       if nums[mid] <  target: lo = mid + 1      // answer is right of mid
//       else:                   hi = mid - 1      // answer is left of mid
//   return -1
//
// TIPS
//   int lo = 0, hi = (int)nums.size() - 1;
//   int mid = lo + (hi - lo) / 2;
//   nums[mid]                       element at index mid
//   nums.size() is UNSIGNED. On an empty vector, nums.size() - 1 is not -1, it
//   is 18446744073709551615. Cast to int first, exactly as written above, every
//   single time you subtract from a size().
//   Write mid as lo + (hi - lo) / 2, not (lo + hi) / 2: the second form can
//   overflow int. Memorise the first one, it is never wrong.
//   Do not name a local variable count / size / min / max / find / data.
//   Those names already exist in std and the error message you get is unreadable.

#include "check.h"

// Task: return the index of target in the sorted vector nums, or -1 if it is
// not there. nums holds distinct values in ascending order.
//   binarySearch({1, 3, 5, 6}, 5) -> 2
//   binarySearch({1, 3, 5, 6}, 2) -> -1
int binarySearch(const vector<int>& nums, int target) {
    // TODO: run the loop above
    // >>>
    int lo = 0, hi = (int)nums.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] == target) return mid;
        if (nums[mid] < target) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
    // <<<
    // STUB: return -1;
}

int main() {
    vector<int> nums = {1, 3, 5, 6};
    EXPECT_EQ(binarySearch(nums, 1), 0);
    EXPECT_EQ(binarySearch(nums, 3), 1);
    EXPECT_EQ(binarySearch(nums, 5), 2);
    EXPECT_EQ(binarySearch(nums, 6), 3);
    EXPECT_EQ(binarySearch(nums, 0), -1);
    EXPECT_EQ(binarySearch(nums, 2), -1);
    EXPECT_EQ(binarySearch(nums, 7), -1);
    EXPECT_EQ(binarySearch(vector<int>({}), 4), -1);
    EXPECT_EQ(binarySearch(vector<int>({4}), 4), 0);
    CHECK_REPORT();
}
