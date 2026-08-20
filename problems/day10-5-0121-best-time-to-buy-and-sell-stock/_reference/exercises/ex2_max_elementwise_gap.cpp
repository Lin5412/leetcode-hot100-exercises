// Exercise 121-2  --  the largest elementwise gap between two arrays
//
// Two vectors of the same length. At index i the gap is a[i] - b[i]. Return the
// largest gap, except that a gap below zero never counts: if every gap is
// negative the answer is 0, meaning "better to do nothing".
//
// TIPS
//   int best = 0;                      seeding with 0 is what makes negative
//                                      gaps impossible to win
//   best = max(best, a[i] - b[i]);
//   for (int i = 0; i < (int)a.size(); ++i) { ... }
//
// Note that seeding an accumulator is a decision, not boilerplate: INT_MIN means
// "any value may win", 0 means "a losing value is replaced by doing nothing".

#include "check.h"

// Task: return the largest a[i] - b[i], or 0 if none of them is positive.
//   maxGap({7, 1, 5, 3, 6, 4}, {7, 1, 1, 1, 1, 1}) -> 5     (index 4: 6 - 1)
//   maxGap({5, 4, 3}, {9, 9, 9})                   -> 0
int maxGap(const vector<int>& a, const vector<int>& b) {
    // TODO: scan both vectors with one index
    // >>>
    int best = 0;
    for (int i = 0; i < (int)a.size(); ++i) {
        best = max(best, a[i] - b[i]);
    }
    return best;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(maxGap(vector<int>({7, 1, 5, 3, 6, 4}), vector<int>({7, 1, 1, 1, 1, 1})), 5);
    EXPECT_EQ(maxGap(vector<int>({10}), vector<int>({4})), 6);
    EXPECT_EQ(maxGap(vector<int>({5, 4, 3}), vector<int>({9, 9, 9})), 0);
    EXPECT_EQ(maxGap(vector<int>({}), vector<int>({})), 0);
    CHECK_REPORT();
}
