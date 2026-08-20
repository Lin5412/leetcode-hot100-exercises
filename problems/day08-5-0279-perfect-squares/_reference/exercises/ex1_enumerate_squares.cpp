// Exercise 279-1  --  enumerating perfect squares without touching a float
//
// Both tasks here look like they want sqrt. They do not. sqrt returns a double,
// and a double that is one ulp below 10000.0 truncates to 99 instead of 100, so
// square-root code written with sqrt needs correction steps that are easy to get
// wrong. Multiplying is exact:
//
//     for (int k = 1; k * k <= n; ++k) ...
//
// The loop runs about sqrt(n) times, which for n = 10^4 is 100. That number
// matters later: the inner loop of the real solution is this loop, so the whole
// algorithm costs n * sqrt(n) = 10^6 steps.
//
// TIPS
//   vector<int> res;
//   res.push_back(k * k);
//   for (int k = 1; k * k <= n; ++k) { ... }
//   return res;
//   k * k stays inside int for every n this problem allows (k <= 100), so there
//   is nothing to widen.

#include "check.h"

// Task 1: every perfect square from 1 up to n, ascending.
//   squaresUpTo(12) -> [1, 4, 9]
//   squaresUpTo(1)  -> [1]
//   squaresUpTo(0)  -> []
vector<int> squaresUpTo(int n) {
    // TODO: collect k * k while it still fits under n
    // >>>
    vector<int> res;
    for (int k = 1; k * k <= n; ++k) {
        res.push_back(k * k);
    }
    return res;
    // <<<
    // STUB: return {};
}

// Task 2: is x itself a perfect square? x is never negative.
//   isPerfectSquare(16) -> true
//   isPerfectSquare(12) -> false
bool isPerfectSquare(int x) {
    // TODO: walk k upwards until k * k reaches x
    // >>>
    for (int k = 0; k * k <= x; ++k) {
        if (k * k == x) return true;
    }
    return false;
    // <<<
    // STUB: return false;
}

int main() {
    EXPECT_EQ(squaresUpTo(12), vector<int>({1, 4, 9}));
    EXPECT_EQ(squaresUpTo(16), vector<int>({1, 4, 9, 16}));
    EXPECT_EQ(squaresUpTo(1), vector<int>({1}));
    EXPECT_EQ(squaresUpTo(0), vector<int>({}));
    EXPECT_EQ((int)squaresUpTo(10000).size(), 100);

    EXPECT_TRUE(isPerfectSquare(16));
    EXPECT_TRUE(isPerfectSquare(1));
    EXPECT_TRUE(isPerfectSquare(10000));
    EXPECT_FALSE(isPerfectSquare(12));
    EXPECT_FALSE(isPerfectSquare(3));
    EXPECT_FALSE(isPerfectSquare(9999));
    CHECK_REPORT();
}
