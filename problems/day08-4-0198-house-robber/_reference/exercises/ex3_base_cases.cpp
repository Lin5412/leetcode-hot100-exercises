// Exercise 198-3  --  the boundary: the cells the transition cannot produce
//
// Exercise 2's rule reads best[i-1] and best[i-2], so it can only be used from
// i = 2 onwards. Cells 0 and 1 have to be written down by hand. That is what a
// "base case" is: not a special trick, just the cells whose predecessors do not
// exist.
//
//     best[0] = nums[0]                  one house, rob it
//     best[1] = max(nums[0], nums[1])    two adjacent houses, take the richer
//
// And one size trap: when the array has a single house, best[1] does not exist
// at all. Deciding what to do about that BEFORE writing the loop is what stops
// the classic out-of-range crash. Here we report the same value twice, which
// makes the caller's life easy, but the important part is that you noticed.
//
// TIPS
//   int n = (int)nums.size();
//   if (n == 0) return make_pair(0, 0);
//   if (n == 1) return make_pair(nums[0], nums[0]);
//   return make_pair(nums[0], max(nums[0], nums[1]));
//   make_pair(a, b) builds a pair<int, int>; read it back as p.first / p.second.
//   Guard the short arrays first, then touch nums[1]. Reversing the two lines is
//   exactly how an index goes out of range.

#include "check.h"

// Task: the first two cells of the table, as (best[0], best[1]).
// For a single house both entries are that house. For no house at all, (0, 0).
//   firstTwo({1, 2, 3, 1}) -> (1, 2)
//   firstTwo({5})          -> (5, 5)
pair<int, int> firstTwo(const vector<int>& nums) {
    // TODO: short arrays first, then the two boundary cells
    // >>>
    int n = (int)nums.size();
    if (n == 0) return make_pair(0, 0);
    if (n == 1) return make_pair(nums[0], nums[0]);
    return make_pair(nums[0], max(nums[0], nums[1]));
    // <<<
    // STUB: return make_pair(-1, -1);
}

int main() {
    EXPECT_EQ(firstTwo(vector<int>({1, 2, 3, 1})), make_pair(1, 2));
    EXPECT_EQ(firstTwo(vector<int>({2, 7, 9, 3, 1})), make_pair(2, 7));
    EXPECT_EQ(firstTwo(vector<int>({4, 1})), make_pair(4, 4));
    EXPECT_EQ(firstTwo(vector<int>({5})), make_pair(5, 5));
    EXPECT_EQ(firstTwo(vector<int>({0, 0, 9})), make_pair(0, 0));
    EXPECT_EQ(firstTwo(vector<int>({})), make_pair(0, 0));
    CHECK_REPORT();
}
