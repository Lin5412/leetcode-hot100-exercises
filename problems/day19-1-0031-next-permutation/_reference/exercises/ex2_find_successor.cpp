// Exercise 31-2  --  find the value that replaces the pivot
//
// Exercise 1 gave you a pivot index p, and told you the suffix v[p+1 .. n-1] is
// non-increasing. To make the whole array just barely bigger, v[p] must be
// replaced by the SMALLEST element of that suffix that is still STRICTLY
// greater than v[p].
//
// Because the suffix is non-increasing, its elements get smaller as you go
// right. So scanning the suffix from the RIGHT, the very first element greater
// than v[p] is automatically the smallest such element. One loop, no sorting.
//
//   v = 1 5 4 3   p = 0        from the right: 3 > 1  -> answer index 3
//   v = 4 2 0 2 3 2 0   p = 2  from the right: 0 > 0? no.  2 > 0? yes -> index 5
//
// Note "strictly greater": with v[p] = 0 the element 0 does NOT qualify.
//
// TIPS
//   for (int j = (int)v.size() - 1; j > p; --j) {
//       if (v[j] > v[p]) return j;
//   }
//   A valid pivot guarantees at least one such j exists (v[p] < v[p+1] already
//   qualifies), so no fallback return is needed -- but g++ warns about a
//   function that can fall off the end, so end with `return p + 1;` anyway.

#include "check.h"

// Task: return the index j > pivot of the rightmost element with v[j] > v[pivot].
//   findSuccessor({1, 2, 3}, 1)    -> 2
//   findSuccessor({1, 5, 4, 3}, 0) -> 3
int findSuccessor(const vector<int>& v, int pivot) {
    // TODO: scan from the right for the first element strictly greater than v[pivot]
    // >>>
    for (int j = (int)v.size() - 1; j > pivot; --j) {
        if (v[j] > v[pivot]) return j;
    }
    return pivot + 1;
    // <<<
    // STUB: return 0;
}

int main() {
    EXPECT_EQ(findSuccessor(vector<int>({1, 2, 3}), 1), 2);
    EXPECT_EQ(findSuccessor(vector<int>({1, 5, 4, 3}), 0), 3);
    EXPECT_EQ(findSuccessor(vector<int>({1, 1, 5}), 1), 2);
    EXPECT_EQ(findSuccessor(vector<int>({2, 3, 1}), 0), 1);
    EXPECT_EQ(findSuccessor(vector<int>({1, 3, 2}), 0), 2);
    EXPECT_EQ(findSuccessor(vector<int>({4, 2, 0, 2, 3, 2, 0}), 2), 5);
    CHECK_REPORT();
}
