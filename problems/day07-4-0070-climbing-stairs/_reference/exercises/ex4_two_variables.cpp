// Exercise 70-4  --  throwing the array away when only two cells are ever read
//
// The array in exercise 3 holds n+1 numbers but the loop only ever looks two cells
// back. Everything older is dead weight. Whenever a 1-D DP reads a fixed window
// of recent cells, the array can be replaced by that many plain variables and
// the space drops from O(n) to O(1). This is worth doing once by hand now,
// because the same trick reappears on grids (#62, #64) as "keep one row".
//
// The one place it goes wrong is the update. Both variables change at once, so
// the new value has to be parked in a third variable first:
//
//     nextTerm = prev + cur;     compute
//     prev = cur;                shift
//     cur = nextTerm;            shift
//
// Assigning cur first destroys the value prev still needs, and the sequence
// silently turns into something else. Do not name that third variable `next`:
// `std::next` exists and `using namespace std;` makes the collision an
// unreadable error.
//
// The exercise is stated on a general two-term sequence so the seeds are not fixed
// to this problem:
//
//     t[0] = a,  t[1] = b,  t[i] = t[i-1] + t[i-2]
//
// TIPS
//   No container at all, three ints and a loop from i = 2 to n.
//   n == 0 must return a and n == 1 must return b, so guard those before the
//   loop (or let the loop simply not run and return the right variable).

#include "check.h"

// Task: return t[n] for the sequence above, using O(1) extra space.
//   nthTerm(1, 1, 5)  -> 8      1 1 2 3 5 8
//   nthTerm(0, 1, 10) -> 55
int nthTerm(int a, int b, int n) {
    // TODO: two rolling variables, shifted once per step
    // >>>
    if (n == 0) return a;
    int prev = a;
    int cur = b;
    for (int i = 2; i <= n; ++i) {
        int nextTerm = prev + cur;
        prev = cur;
        cur = nextTerm;
    }
    return cur;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(nthTerm(1, 1, 1), 1);
    EXPECT_EQ(nthTerm(1, 1, 2), 2);
    EXPECT_EQ(nthTerm(1, 1, 5), 8);
    EXPECT_EQ(nthTerm(1, 1, 10), 89);
    EXPECT_EQ(nthTerm(0, 1, 10), 55);
    EXPECT_EQ(nthTerm(2, 3, 4), 13);
    EXPECT_EQ(nthTerm(5, 7, 1), 7);
    EXPECT_EQ(nthTerm(5, 7, 0), 5);
    EXPECT_EQ(nthTerm(1, 1, 45), 1836311903);
    CHECK_REPORT();
}
