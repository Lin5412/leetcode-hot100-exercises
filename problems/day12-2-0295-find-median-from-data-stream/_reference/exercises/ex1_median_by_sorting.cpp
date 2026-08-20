// Exercise 295-1  --  what "median" means, and the integer division trap
//
// TIPS
//   sort(v.begin(), v.end());        <algorithm>, already included
//   int n = (int)v.size();
//   n odd  -> the median is v[n / 2]
//   n even -> the median is the average of v[n / 2 - 1] and v[n / 2]
//   (a + b) / 2.0                    2.0, NOT 2
//
// (1 + 2) / 2 is integer division and gives 1. The function below returns double,
// but that changes nothing: the division happens first, in int, and only the
// finished 1 gets widened to 1.0. Writing 2.0 forces the whole expression to
// double. `n / 2` on the other hand is meant to be integer division -- that one
// is an index.
//
// The parameter is taken BY VALUE (no &), so sorting it here does not touch the
// caller's vector.

#include "check.h"

// Task: the median of v. v is never empty.
//   medianOfVector({2, 3, 4}) -> 3.0
//   medianOfVector({2, 3})    -> 2.5
double medianOfVector(vector<int> v) {
    // TODO: sort, then split on the parity of the size
    // >>>
    sort(v.begin(), v.end());
    int n = (int)v.size();
    if (n % 2 == 1) return v[n / 2];
    return (v[n / 2 - 1] + v[n / 2]) / 2.0;
    // <<<
    // STUB: return 0.0;
}

int main() {
    EXPECT_EQ(medianOfVector(vector<int>({2, 3, 4})), 3.0);
    EXPECT_EQ(medianOfVector(vector<int>({2, 3})), 2.5);
    EXPECT_EQ(medianOfVector(vector<int>({1, 2})), 1.5);
    EXPECT_EQ(medianOfVector(vector<int>({5})), 5.0);
    EXPECT_EQ(medianOfVector(vector<int>({9, 1, 3, 7})), 5.0);
    EXPECT_EQ(medianOfVector(vector<int>({-3, -1})), -2.0);
    CHECK_REPORT();
}
