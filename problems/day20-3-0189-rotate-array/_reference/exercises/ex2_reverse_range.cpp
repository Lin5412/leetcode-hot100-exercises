// Exercise 189-2  --  reverse only a slice of the vector
//
// Same loop as exercise 1, except the two ends arrive as arguments. This one
// function covers both halves you will need later:
//   reverseRange(v, 0, k - 1)     turns the first k elements around
//   reverseRange(v, k, n - 1)     turns the remaining n - k around
//
// TIPS
//   void reverseRange(vector<int>& v, int l, int r)    l and r are both INCLUSIVE
//   while (l < r) { swap(v[l], v[r]); ++l; --r; }      l and r are plain ints and
//                                                      are yours to move; you do not
//                                                      need extra copies of them
//   An empty or single-element range (l >= r) must simply do nothing.
//
//   The <algorithm> equivalent is `reverse(v.begin() + l, v.begin() + r + 1);`
//   -- note the + 1: the second iterator points one PAST the last element to touch.

#include "check.h"

// Task: reverse v[l..r] in place and leave everything outside that range alone.
//   {1, 2, 3, 4, 5}, l = 0, r = 2 -> {3, 2, 1, 4, 5}
//   {1, 2, 3, 4, 5}, l = 2, r = 4 -> {1, 2, 5, 4, 3}
void reverseRange(vector<int>& v, int l, int r) {
    // TODO: the exercise-1 loop, but bounded by l and r
    // >>>
    while (l < r) {
        swap(v[l], v[r]);
        ++l;
        --r;
    }
    // <<<
}

int main() {
    vector<int> a = {1, 2, 3, 4, 5};
    reverseRange(a, 0, 2);
    EXPECT_EQ(a, vector<int>({3, 2, 1, 4, 5}));

    vector<int> b = {1, 2, 3, 4, 5};
    reverseRange(b, 2, 4);
    EXPECT_EQ(b, vector<int>({1, 2, 5, 4, 3}));

    vector<int> c = {1, 2, 3, 4, 5};
    reverseRange(c, 0, 4);
    EXPECT_EQ(c, vector<int>({5, 4, 3, 2, 1}));

    vector<int> d = {1, 2, 3};
    reverseRange(d, 1, 1);
    EXPECT_EQ(d, vector<int>({1, 2, 3}));

    vector<int> e = {8, 7};
    reverseRange(e, 0, 1);
    EXPECT_EQ(e, vector<int>({7, 8}));
    CHECK_REPORT();
}
