// Exercise 15-2  --  two-sum on a SORTED array, with two pointers
//
// On a sorted array you never have to search for the partner of a number: the
// sum of the two ends tells you which end is wrong.
//
//   l = 0, r = n - 1
//   while (l < r):
//       total = v[l] + v[r]
//       total < target ->  the sum is too small; the only way up is  ++l
//       total > target ->  the sum is too big;   the only way down is --r
//       total == target -> record the pair, then move BOTH (++l and --r),
//                          because v[l] and v[r] each have exactly one partner
//                          left in the window and it was just used
//
// This is O(n) with no hash table, and it is the reason problem 15 sorts first.
//
// TIPS
//   The loop shape is exercise 11-2's. Recording a pair is exercise 15-1's
//   res.push_back({v[l], v[r]});
//   Name the running sum `total`, not `sum`: short names like count / max /
//   min / size / data collide with names from std and produce error messages
//   that point nowhere near the real problem.

#include "check.h"

// Task: every pair of positions l < r with v[l] + v[r] == target, reported as
// the two VALUES, smaller first. v is sorted ascending and has no duplicates,
// so no pair can appear twice.
//   pairsSummingTo({-4, -1, 0, 1, 2}, 0)   -> [[-1, 1]]
//   pairsSummingTo({1, 2, 3, 4, 5, 6}, 7)  -> [[1, 6], [2, 5], [3, 4]]
//   pairsSummingTo({1, 2}, 100)            -> []
vector<vector<int>> pairsSummingTo(const vector<int>& v, int target) {
    // TODO: walk the two ends inwards according to the three cases above
    // >>>
    vector<vector<int>> res;
    int l = 0, r = (int)v.size() - 1;
    while (l < r) {
        int total = v[l] + v[r];
        if (total < target) {
            ++l;
        } else if (total > target) {
            --r;
        } else {
            res.push_back({v[l], v[r]});
            ++l;
            --r;
        }
    }
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(pairsSummingTo(vector<int>({-4, -1, 0, 1, 2}), 0),
              vector<vector<int>>({{-1, 1}}));
    EXPECT_EQ(pairsSummingTo(vector<int>({1, 2, 3, 4, 5, 6}), 7),
              vector<vector<int>>({{1, 6}, {2, 5}, {3, 4}}));
    EXPECT_EQ(pairsSummingTo(vector<int>({-5, -2, 0, 3, 7}), 1),
              vector<vector<int>>({{-2, 3}}));
    EXPECT_EQ(pairsSummingTo(vector<int>({1, 2}), 100), vector<vector<int>>({}));
    EXPECT_EQ(pairsSummingTo(vector<int>({4}), 4), vector<vector<int>>({}));
    EXPECT_EQ(pairsSummingTo(vector<int>({}), 0), vector<vector<int>>({}));
    CHECK_REPORT();
}
