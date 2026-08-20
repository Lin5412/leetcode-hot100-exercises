// Exercise 283-3  --  overwriting the tail
//
// Exercise 2 left the end of the array holding stale copies. Since the elements
// that were dropped were all zeros, and the array keeps its length, the finish
// is to write zeros over everything from the write index on.
//
// TIPS
//   for (int i = start; i < (int)v.size(); ++i) v[i] = value;
//   When start is already v.size() the loop body runs zero times, which is the
//   correct behaviour -- no special case is needed.
//   Comparing an int against v.size() directly compiles but warns, because
//   size() is unsigned. Cast it: (int)v.size().

#include "check.h"

// Task: set every element from index `start` to the end to `value`. `start` is
// never negative and may equal v.size(), which means "do nothing".
//   v = {1, 3, 12, 3, 12}, start = 3, value = 0  ->  v becomes {1, 3, 12, 0, 0}
//   v = {1, 2}, start = 2, value = 9             ->  v stays {1, 2}
void fillFrom(vector<int>& v, int start, int value) {
    // TODO: one loop
    // >>>
    for (int i = start; i < (int)v.size(); ++i) v[i] = value;
    // <<<
    // STUB: (void)start;
}

int main() {
    vector<int> a = {1, 3, 12, 3, 12};
    fillFrom(a, 3, 0);
    EXPECT_EQ(a, vector<int>({1, 3, 12, 0, 0}));

    vector<int> b = {1, 2};
    fillFrom(b, 2, 9);
    EXPECT_EQ(b, vector<int>({1, 2}));

    vector<int> c = {4, 5, 6};
    fillFrom(c, 0, 7);
    EXPECT_EQ(c, vector<int>({7, 7, 7}));

    vector<int> d = {};
    fillFrom(d, 0, 1);
    EXPECT_EQ(d, vector<int>({}));
    CHECK_REPORT();
}
