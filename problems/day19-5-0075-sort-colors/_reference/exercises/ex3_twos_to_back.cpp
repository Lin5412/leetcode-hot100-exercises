// Exercise 75-3  --  push every 2 to the back, and the one trap in doing so
//
// Mirror of exercise 2, with a boundary coming in from the right:
//
//       everything at indices (high, n)  is a 2
//
// so `high` starts at n - 1 and moves left. The walking index i still moves
// right, and the two meet in the middle -- which means the loop ends at
// i > high, NOT at i == n. Once i passes high there is nothing left to examine.
//
// THE TRAP. After swapping v[i] with v[high] you must NOT advance i.
// The element that just landed on position i arrived from the far right end and
// has never been looked at -- it may itself be a 2. Advancing past it strands a
// 2 in the middle of the array. In exercise 2 the incoming element was always one
// that i had already examined, so advancing was safe there; here it is not.
// This asymmetry is the whole reason a `for (int i = 0; i < n; ++i)` header
// cannot express this loop: some iterations must not increment i. Use `while`.
//
// TIPS
//   int i = 0;
//   int high = (int)v.size() - 1;
//   while (i <= high) {
//       if (v[i] == 2) {
//           swap(v[i], v[high]);
//           --high;                 and deliberately no ++i here
//       } else {
//           ++i;
//       }
//   }

#include "check.h"

// Reports whether every 2 sits after every non-2. Already written.
bool twosLast(const vector<int>& v) {
    bool seenTwo = false;
    for (int x : v) {
        if (x != 2 && seenTwo) return false;
        if (x == 2) seenTwo = true;
    }
    return true;
}

// Task: return v rearranged so that all the 2s come last.
//   moveTwosToBack({2, 0, 2, 1, 1, 0}) -> some arrangement ending 2, 2
vector<int> moveTwosToBack(vector<int> v) {
    // TODO: boundary `high` walking left, i walking right, while (i <= high)
    // >>>
    int i = 0;
    int high = (int)v.size() - 1;
    while (i <= high) {
        if (v[i] == 2) {
            swap(v[i], v[high]);
            --high;
        } else {
            ++i;
        }
    }
    return v;
    // <<<
    // STUB: return v;
}

int main() {
    vector<int> r1 = moveTwosToBack(vector<int>({2, 0, 2, 1, 1, 0}));
    EXPECT_TRUE(twosLast(r1));
    EXPECT_SET_EQ(r1, vector<int>({0, 0, 1, 1, 2, 2}));

    vector<int> r2 = moveTwosToBack(vector<int>({1, 2, 2, 1}));
    EXPECT_TRUE(twosLast(r2));
    EXPECT_SET_EQ(r2, vector<int>({1, 1, 2, 2}));

    vector<int> r3 = moveTwosToBack(vector<int>({2, 2, 0}));
    EXPECT_TRUE(twosLast(r3));
    EXPECT_SET_EQ(r3, vector<int>({0, 2, 2}));

    vector<int> r4 = moveTwosToBack(vector<int>({2, 2, 2}));
    EXPECT_TRUE(twosLast(r4));

    vector<int> r5 = moveTwosToBack(vector<int>({0, 1}));
    EXPECT_TRUE(twosLast(r5));

    CHECK_REPORT();
}
