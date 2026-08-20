// Exercise 300-1  --  subarray versus subsequence, on the same "ending here" state
//
// Two words that are constantly confused and mean different things:
//
//   subarray / substring   a contiguous slice. Dropping a middle element is not
//                          allowed. [10, 9, 2, 5, 3, 7] contains [2, 5, 3].
//   subsequence            keep the original order, drop whatever you like.
//                          [10, 9, 2, 5, 3, 7] contains [2, 3, 7].
//
// The real problem asks for the longest strictly increasing SUBSEQUENCE. This
// exercise asks for the longest strictly increasing SUBARRAY, which is much easier
// and is here for the contrast: on [10, 9, 2, 5, 3, 7, 101, 18] the longest run
// is 3 ([3, 7, 101]) while the longest subsequence is 4 ([2, 3, 7, 101]).
//
// The state is problem 152's "ending exactly here" again:
//
//     run[i] = length of the longest increasing run ENDING at index i
//     run[i] = run[i-1] + 1 if nums[i] > nums[i-1], otherwise 1
//
// and, as always with that state, the answer is the largest cell anywhere, not
// the last one. Because the transition only reads the immediately preceding
// cell, the table collapses into a single int -- so this one is O(n) time and
// O(1) space. The subsequence version cannot do that, and exercise 2 shows why.
//
// Strictly increasing means `>`, not `>=`: [7, 7, 7] has answer 1, not 3.
//
// TIPS
//   int n = (int)nums.size();
//   if (n == 0) return 0;
//   int run = 1;
//   int best = 1;
//   if (nums[i] > nums[i - 1]) ++run; else run = 1;
//   best = max(best, run);
//   Do not name the counter `count`; `count` is also a std algorithm and the
//   error message you get is unreadable.

#include "check.h"

// Task: length of the longest strictly increasing contiguous run.
//   longestIncreasingRun({10, 9, 2, 5, 3, 7, 101, 18}) -> 3
//   longestIncreasingRun({7, 7, 7})                    -> 1
int longestIncreasingRun(const vector<int>& nums) {
    // TODO: extend the run while it grows, restart at 1 when it does not
    // >>>
    int n = (int)nums.size();
    if (n == 0) return 0;
    int run = 1;
    int best = 1;
    for (int i = 1; i < n; ++i) {
        if (nums[i] > nums[i - 1]) {
            ++run;
        } else {
            run = 1;
        }
        best = max(best, run);
    }
    return best;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(longestIncreasingRun(vector<int>({10, 9, 2, 5, 3, 7, 101, 18})), 3);
    EXPECT_EQ(longestIncreasingRun(vector<int>({1, 2, 3, 4})), 4);
    EXPECT_EQ(longestIncreasingRun(vector<int>({7, 7, 7})), 1);
    EXPECT_EQ(longestIncreasingRun(vector<int>({4, 3, 2, 1})), 1);
    EXPECT_EQ(longestIncreasingRun(vector<int>({0, 1, 0, 3, 2, 3})), 2);
    EXPECT_EQ(longestIncreasingRun(vector<int>({5})), 1);
    EXPECT_EQ(longestIncreasingRun(vector<int>({})), 0);
    CHECK_REPORT();
}
