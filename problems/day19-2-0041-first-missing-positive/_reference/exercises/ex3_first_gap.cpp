// Exercise 41-3  --  read the answer off a placed array
//
// Suppose every value in 1..n that could reach its home already did, so the
// array now looks like 1 2 3 ... wherever possible, with junk (out of range
// values, or duplicates) in the leftover slots. Then:
//
//   the first index i with v[i] != i + 1  ->  the answer is i + 1
//   no such index at all                  ->  the array is exactly 1..n, so
//                                             the answer is n + 1
//
//   {1, -1, 3, 4}  -> index 1 holds -1, not 2  -> 2
//   {1, 2, 3}      -> nothing missing          -> 4
//
// That n+1 case is why the answer is always inside 1..n+1: n slots can hold at
// most n distinct positive values, so something in 1..n+1 must be absent.
//
// TIPS
//   int n = (int)v.size();
//   for (int i = 0; i < n; ++i) {
//       if (v[i] != i + 1) return i + 1;
//   }
//   return n + 1;

#include "check.h"

// Task: smallest positive integer missing from an already placed array.
//   firstMissing({1, 2, 3})    -> 4
//   firstMissing({1, -1, 3, 4}) -> 2
int firstMissing(const vector<int>& v) {
    // TODO: first slot that does not hold its own index plus one
    // >>>
    int n = (int)v.size();
    for (int i = 0; i < n; ++i) {
        if (v[i] != i + 1) return i + 1;
    }
    return n + 1;
    // <<<
    // STUB: return 0;
}

int main() {
    EXPECT_EQ(firstMissing(vector<int>({1, 2, 3})), 4);
    EXPECT_EQ(firstMissing(vector<int>({1, -1, 3, 4})), 2);
    EXPECT_EQ(firstMissing(vector<int>({1, 2, 0})), 3);
    EXPECT_EQ(firstMissing(vector<int>({7, 8, 9, 11, 12})), 1);
    EXPECT_EQ(firstMissing(vector<int>({1})), 2);
    EXPECT_EQ(firstMissing(vector<int>({1, 1})), 2);
    CHECK_REPORT();
}
