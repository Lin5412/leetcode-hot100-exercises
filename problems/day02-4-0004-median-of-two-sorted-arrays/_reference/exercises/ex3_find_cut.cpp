// Exercise 4-3  --  binary search for the correct cut
//
// Exercise 2 checks one candidate cut. This exercise finds the right one.
//
// Two ideas make the search possible.
//
// (1) One number determines both cuts. The left half of the merged array must
//     hold exactly half = (m + n + 1) / 2 elements (the +1 puts the extra
//     element on the left when the total is odd). So once you pick i, the other
//     cut is forced: j = half - i. There is only ONE unknown, and it lives in
//     the range [0, m].
//
// (2) The unknown is monotone. Move i one step right and a's left side can only
//     grow while b's left side can only shrink, so:
//        leftMax(a, i) > rightMin(b, j)  ->  you took too many from a, go left
//        leftMax(b, j) > rightMin(a, i)  ->  you took too few from a, go right
//        neither                         ->  the cut is correct, stop
//     That is an ordinary binary search over i, with the same closed-range
//     template as problem 35 -- only the comparison changed.
//
//   lo = 0, hi = m
//   while lo <= hi:
//       i = lo + (hi - lo) / 2
//       j = half - i
//       if leftMax(a, i) > rightMin(b, j): hi = i - 1
//       elif leftMax(b, j) > rightMin(a, i): lo = i + 1
//       else: return i
//   return -1        // unreachable when a is the shorter array
//
// PRECONDITION, and the reason the real solution swaps its two arguments first:
// a must be the SHORTER array. Only then is j = half - i guaranteed to land
// inside [0, n] for every i in [0, m]. The assertions below all respect this.
//
// TIPS
//   leftMax and rightMin from exercise 2 are already written for you below.
//   int m = (int)a.size(), n = (int)b.size();
//   int half = (m + n + 1) / 2;
//   int i = lo + (hi - lo) / 2;
//   Careful with the loop bounds: hi starts at m, not m - 1. Cutting a after
//   all m of its elements is a legal cut, so m is a legal answer.

#include "check.h"

int leftMax(const vector<int>& v, int i) {
    return (i == 0) ? INT_MIN : v[i - 1];
}

int rightMin(const vector<int>& v, int i) {
    return (i == (int)v.size()) ? INT_MAX : v[i];
}

// Task: how many elements of a belong to the left half of the merged array?
// a is the shorter array; the answer is the i in [0, a.size()] whose cut is
// correct. Values are distinct, so that i is unique.
//   findCut({2}, {1, 3})    -> 1     left half is {1, 2}, one element from a
//   findCut({5, 6}, {1, 2, 3, 4}) -> 0
int findCut(const vector<int>& a, const vector<int>& b) {
    // TODO: binary search over i
    // >>>
    int m = (int)a.size(), n = (int)b.size();
    int half = (m + n + 1) / 2;
    int lo = 0, hi = m;
    while (lo <= hi) {
        int i = lo + (hi - lo) / 2;
        int j = half - i;
        if (leftMax(a, i) > rightMin(b, j)) hi = i - 1;
        else if (leftMax(b, j) > rightMin(a, i)) lo = i + 1;
        else return i;
    }
    return -1;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(findCut(vector<int>({2}), vector<int>({1, 3})), 1);
    EXPECT_EQ(findCut(vector<int>({1, 2}), vector<int>({3, 4})), 2);
    EXPECT_EQ(findCut(vector<int>({}), vector<int>({1, 2, 3})), 0);
    EXPECT_EQ(findCut(vector<int>({5, 6}), vector<int>({1, 2, 3, 4})), 0);
    EXPECT_EQ(findCut(vector<int>({1, 10}), vector<int>({2, 3, 4, 20})), 1);
    EXPECT_EQ(findCut(vector<int>({3}), vector<int>({1, 2, 4, 5})), 1);
    EXPECT_EQ(findCut(vector<int>({7}), vector<int>({1, 2, 3})), 0);
    CHECK_REPORT();
}
