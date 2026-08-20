// Exercise 416-1  --  turn the question into a knapsack question
//
// "Split nums into two groups with equal sums" sounds like a partition problem,
// but it is not. If the two halves are equal, each of them is exactly total / 2.
// So the only thing you ever have to search for is ONE subset whose sum equals
// total / 2; the rest of the elements are automatically the other half.
//
// Two consequences you must nail down before any DP:
//   - an odd total can never be split, answer is false immediately;
//   - an even total gives you a fixed target number, and the problem becomes
//     "can some subset of nums add up to target?" -- a 0/1 knapsack where the
//     item's weight and its value are the same number.
//
// TIPS
//   int total = 0;
//   for (int x : nums) total += x;
//       or, same thing in one line:
//   int total = accumulate(nums.begin(), nums.end(), 0);
//       (the third argument is the starting value AND fixes the result type:
//        pass 0, an int, not 0.0)
//   if (total % 2 != 0) return -1;
//   return total / 2;
//   Do not name the variable `sum` or `count`; `total` is safe.

#include "check.h"

// Task: return the sum each half must reach, or -1 when the total is odd and no
// split can exist.
//   halfTarget({1, 5, 11, 5}) -> 11      total 22
//   halfTarget({1, 2, 3, 5})  -> -1      total 11, odd
int halfTarget(const vector<int>& nums) {
    // TODO: add everything up, reject an odd total, return half
    // >>>
    int total = 0;
    for (int x : nums) total += x;
    if (total % 2 != 0) return -1;
    return total / 2;
    // <<<
    // STUB: return 0;
}

int main() {
    EXPECT_EQ(halfTarget(vector<int>({1, 5, 11, 5})), 11);
    EXPECT_EQ(halfTarget(vector<int>({1, 2, 3, 5})), -1);
    EXPECT_EQ(halfTarget(vector<int>({2, 2})), 2);
    EXPECT_EQ(halfTarget(vector<int>({7})), -1);
    // An even total only says a split is not ruled out yet; a single 100 can
    // obviously not be halved, and the DP is what finds that out.
    EXPECT_EQ(halfTarget(vector<int>({100})), 50);
    EXPECT_EQ(halfTarget(vector<int>({1, 1, 1, 1})), 2);
    EXPECT_EQ(halfTarget(vector<int>({3, 3, 3, 4, 5})), 9);
    CHECK_REPORT();
}
