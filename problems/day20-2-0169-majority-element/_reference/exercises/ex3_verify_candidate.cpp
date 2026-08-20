// Exercise 169-3  --  does x really occupy more than half of the array?
//
// Exercise 2 always returns something, even when the array has no majority at all
// (try {1, 2, 3} on paper: the seat ends up holding 3). This problem promises a
// majority exists, so one pass is enough -- but the general Boyer-Moore algorithm
// is two passes: vote, then verify. This exercise is the second pass.
//
// TIPS
//   int hits = 0;
//   for (int y : nums) if (y == x) ++hits;
//   (int)nums.size()                 size() is unsigned (size_t); cast it before
//                                    comparing it with an int, or the compiler warns
//   hits > (int)nums.size() / 2      integer division truncates, which is exactly
//                                    the floor(n / 2) the statement talks about
//   (int)count(nums.begin(), nums.end(), x)     the <algorithm> one-liner that does
//                                    the counting loop for you

#include "check.h"

// Task: return true iff x appears more than floor(n / 2) times in nums.
//   isMajority({3, 2, 3}, 3)    -> true    (2 of 3)
//   isMajority({1, 1, 2, 2}, 1) -> false   (2 of 4 is not MORE than 2)
bool isMajority(const vector<int>& nums, int x) {
    // TODO: count the copies of x and compare against half the length
    // >>>
    int hits = 0;
    for (int y : nums) {
        if (y == x) ++hits;
    }
    return hits > (int)nums.size() / 2;
    // <<<
    // STUB: return false;
}

int main() {
    EXPECT_TRUE(isMajority(vector<int>({3, 2, 3}), 3));
    EXPECT_TRUE(isMajority(vector<int>({5}), 5));
    EXPECT_TRUE(isMajority(vector<int>({1, 1, 1, 2}), 1));
    EXPECT_FALSE(isMajority(vector<int>({3, 2, 3}), 2));
    EXPECT_FALSE(isMajority(vector<int>({1, 1, 2, 2}), 1));
    EXPECT_FALSE(isMajority(vector<int>({1, 2, 3}), 3));
    CHECK_REPORT();
}
