// Exercise 287-1  --  read the array as a linked list
//
// nums has n + 1 slots and every value sits in 1..n, so a value is always a legal
// index of the array. That lets you read "the value stored at i" as "the index i
// points at":
//
//     i  ->  nums[i]
//
// Following that arrow forever is exactly walking a linked list whose nodes are
// indices and whose `next` pointer is the stored value. The walk can never leave
// the array and can never stop, so it must eventually repeat a node: there is a
// cycle. Two indices holding the same value point at the same node, which is what
// makes the duplicate detectable as a cycle entrance later on.
//
// Index 0 is special: every value is at least 1, so no arrow ever points AT 0.
// Node 0 can therefore never be part of a cycle, which is why the walk always
// starts there -- it guarantees you enter the cycle from outside it.
//
// TIPS
//   int cur = start;
//   cur = nums[cur];                     one step along the arrow
//   for (int t = 0; t < steps; ++t) { ... }
//
// Example: nums = {1, 3, 4, 2, 2} gives the walk 0 -> 1 -> 3 -> 2 -> 4 -> 2 -> 4 ...

#include "check.h"

// Task: start at index `start`, take exactly `steps` arrows, return where you are.
// `steps` may be 0.
//   walk({1, 3, 4, 2, 2}, 0, 2) -> 3
int walk(const vector<int>& nums, int start, int steps) {
    // TODO: follow the arrow `steps` times
    // >>>
    int cur = start;
    for (int t = 0; t < steps; ++t) {
        cur = nums[cur];
    }
    return cur;
    // <<<
    // STUB: return -1;
}

int main() {
    vector<int> a = {1, 3, 4, 2, 2};
    EXPECT_EQ(walk(a, 0, 0), 0);
    EXPECT_EQ(walk(a, 0, 1), 1);
    EXPECT_EQ(walk(a, 0, 2), 3);
    EXPECT_EQ(walk(a, 0, 3), 2);
    EXPECT_EQ(walk(a, 0, 4), 4);
    EXPECT_EQ(walk(a, 0, 5), 2);
    EXPECT_EQ(walk(a, 0, 6), 4);
    EXPECT_EQ(walk(a, 3, 1), 2);

    vector<int> b = {3, 3, 3, 3, 3};
    EXPECT_EQ(walk(b, 0, 1), 3);
    EXPECT_EQ(walk(b, 0, 9), 3);
    CHECK_REPORT();
}
