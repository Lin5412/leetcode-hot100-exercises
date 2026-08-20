// Exercise 128-2  --  which values START a consecutive run
//
// Take the distinct values of nums and imagine them laid out on the number line.
// They fall into maximal runs of consecutive integers. A value x begins a run
// exactly when x - 1 is NOT present:
//
//     {100, 4, 200, 1, 3, 2}   ->  runs {1,2,3,4}, {100}, {200}
//     starts: 1 (0 absent), 100 (99 absent), 200 (199 absent)
//     not starts: 2, 3, 4 -- each has its predecessor present
//
// This one test is what makes the O(n) solution possible: without it you would
// re-count the same run once per member.
//
// TIPS
//   unordered_set<int> seen(nums.begin(), nums.end());
//   if (seen.count(x - 1) == 0) { ... }      x has no predecessor -> x starts a run
//   for (int x : seen) { ... }               walking the SET, not the vector, so a
//                                            duplicated value is considered once
//   vector<int> out;  out.push_back(x);
//
// The check below ignores the order of your result, so do not sort anything.

#include "check.h"

// Task: return every distinct value of nums that starts a consecutive run.
//   runStarts({100, 4, 200, 1, 3, 2}) -> {1, 100, 200}   (in any order)
//   runStarts({5, 5, 6})              -> {5}
vector<int> runStarts(const vector<int>& nums) {
    // TODO: build the set, keep the values whose predecessor is missing
    // >>>
    unordered_set<int> seen(nums.begin(), nums.end());
    vector<int> out;
    for (int x : seen) {
        if (seen.count(x - 1) == 0) out.push_back(x);
    }
    return out;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_SET_EQ(runStarts(vector<int>({100, 4, 200, 1, 3, 2})),
                  vector<int>({1, 100, 200}));
    EXPECT_SET_EQ(runStarts(vector<int>({5, 5, 6})), vector<int>({5}));
    EXPECT_SET_EQ(runStarts(vector<int>({1, 2, 3})), vector<int>({1}));
    EXPECT_SET_EQ(runStarts(vector<int>({-1, 1, 0})), vector<int>({-1}));
    EXPECT_SET_EQ(runStarts(vector<int>({})), vector<int>({}));
    CHECK_REPORT();
}
