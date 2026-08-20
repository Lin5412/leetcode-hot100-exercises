// Exercise 31-1  --  find the pivot: the last place where the array still rises
//
// Read the array from the RIGHT. A suffix that never rises, like  5 4 4 2 ,
// is already the largest arrangement of exactly those numbers -- no rearranging
// inside it can produce anything bigger. So the only position worth touching is
// the LAST index i with
//       v[i] < v[i + 1]
// and everything to the right of i is non-increasing. Call that index the pivot.
//
//   1 2 3        pivot = 1    (v[1]=2 < v[2]=3)
//   1 5 4 3      pivot = 0    (v[0]=1 < v[1]=5)
//   3 2 1        pivot = -1   (never rises: already the largest permutation)
//
// TIPS
//   int n = (int)v.size();               cast FIRST, see the warning below
//   for (int i = n - 2; i >= 0; --i) {   start at the second to last element
//       if (v[i] < v[i + 1]) return i;   scanning right to left, the first hit
//   }                                    IS the last such index
//   return -1;
//
//   v.size() has type size_t, which is UNSIGNED. Write
//       for (size_t i = v.size() - 2; i >= 0; --i)
//   and the loop never ends, because an unsigned value is always >= 0, and
//   v.size() - 2 on a 1-element vector is not -1 but a huge positive number.
//   Whenever a loop has to be able to reach -1, cast size() to int first.

#include "check.h"

// Task: return the pivot as described above, or -1 if the array never rises.
//   findPivot({1, 2, 3})    -> 1
//   findPivot({3, 2, 1})    -> -1
int findPivot(const vector<int>& v) {
    // TODO: scan from the right for the first i with v[i] < v[i + 1]
    // >>>
    int n = (int)v.size();
    for (int i = n - 2; i >= 0; --i) {
        if (v[i] < v[i + 1]) return i;
    }
    return -1;
    // <<<
    // STUB: return 0;
}

int main() {
    EXPECT_EQ(findPivot(vector<int>({1, 2, 3})), 1);
    EXPECT_EQ(findPivot(vector<int>({3, 2, 1})), -1);
    EXPECT_EQ(findPivot(vector<int>({1, 5, 4, 3})), 0);
    EXPECT_EQ(findPivot(vector<int>({1, 1, 5})), 1);
    EXPECT_EQ(findPivot(vector<int>({2, 3, 1})), 0);
    EXPECT_EQ(findPivot(vector<int>({5, 4, 4, 2})), -1);
    EXPECT_EQ(findPivot(vector<int>({1})), -1);
    CHECK_REPORT();
}
