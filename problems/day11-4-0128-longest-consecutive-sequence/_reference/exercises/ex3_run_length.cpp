// Exercise 128-3  --  how far does a run reach upward
//
// Given a starting value, walk upward one integer at a time while the set still
// contains the next value. This is a while loop over VALUES, not over indices --
// nothing here scans the array.
//
// TIPS
//   unordered_set<int> seen(nums.begin(), nums.end());
//   int len = 0;
//   int cur = start;
//   while (seen.count(cur) > 0) {
//       ++len;
//       ++cur;
//   }
//   return len;
//
// If start itself is missing the loop body never runs and the answer is 0, which
// is the wanted behaviour -- no special case needed.

#include "check.h"

// Task: with the distinct values of nums on the number line, return how many
// consecutive values start, start + 1, start + 2, ... are all present. 0 if
// start itself is absent.
//   runLength({100, 4, 200, 1, 3, 2}, 1)   -> 4      (1, 2, 3, 4)
//   runLength({100, 4, 200, 1, 3, 2}, 3)   -> 2      (3, 4)
//   runLength({100, 4, 200, 1, 3, 2}, 5)   -> 0
int runLength(const vector<int>& nums, int start) {
    // TODO: the while loop above
    // >>>
    unordered_set<int> seen(nums.begin(), nums.end());
    int len = 0;
    int cur = start;
    while (seen.count(cur) > 0) {
        ++len;
        ++cur;
    }
    return len;
    // <<<
    // STUB: return -1;
}

int main() {
    vector<int> v = {100, 4, 200, 1, 3, 2};
    EXPECT_EQ(runLength(v, 1), 4);
    EXPECT_EQ(runLength(v, 3), 2);
    EXPECT_EQ(runLength(v, 100), 1);
    EXPECT_EQ(runLength(v, 5), 0);
    EXPECT_EQ(runLength(vector<int>({7, 7, 8}), 7), 2);
    EXPECT_EQ(runLength(vector<int>({}), 0), 0);
    CHECK_REPORT();
}
