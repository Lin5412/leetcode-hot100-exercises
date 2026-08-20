// Exercise 142-2  --  measure a cycle with a do-while loop
//
// Given any node that sits inside the cycle, walking `next` repeatedly comes
// back to that same node. Counting the steps gives the length of the cycle.
// You will not use this number in the final solution, but the proof written in
// _reference/notes.md is stated in terms of it, and the loop shape below is one
// you have not written yet.
//
// The obvious `while (p != start)` does not work here: p starts AT start, so
// the loop body never runs and you return 0. C++ has a loop that runs the body
// first and tests afterwards:
//
//   TIPS
//     ListNode* p = start;
//     int steps = 0;
//     do {
//         ...
//     } while (p != start);       note the semicolon after the closing paren
//
// Inside the body you advance p and count. `start == nullptr` has to be handled
// before the loop, otherwise the first `p->next` crashes.
//
// If you forget to advance p, this runs forever. That is the one bug in this
// exercise that does not print anything -- kill it with Ctrl+C and look at the
// body again.

#include "check.h"

// Task: how many nodes are on the cycle that `start` belongs to?
//   a node on the cycle 1 -> 2 -> 3 -> 1   -> 3
//   a node pointing at itself              -> 1
//   nullptr                                -> 0
int cycleLength(ListNode* start) {
    // TODO: the do-while above
    // >>>
    if (start == nullptr) return 0;
    ListNode* p = start;
    int steps = 0;
    do {
        p = p->next;
        ++steps;
    } while (p != start);
    return steps;
    // <<<
    // STUB: return -1;
}

int main() {
    // [3, 2, 0, -4] with the tail linked back to index 1: the cycle is 3 long
    ListNode* a = buildList({3, 2, 0, -4});
    nodeAt(a, 3)->next = nodeAt(a, 1);
    EXPECT_EQ(cycleLength(nodeAt(a, 1)), 3);
    EXPECT_EQ(cycleLength(nodeAt(a, 3)), 3);

    // [1, 2, 3, 4, 5, 6] with the tail linked back to index 3: 3 long as well
    ListNode* b = buildList({1, 2, 3, 4, 5, 6});
    nodeAt(b, 5)->next = nodeAt(b, 3);
    EXPECT_EQ(cycleLength(nodeAt(b, 4)), 3);

    // a single node pointing at itself
    ListNode* c = buildList({7});
    c->next = c;
    EXPECT_EQ(cycleLength(c), 1);

    EXPECT_EQ(cycleLength(nullptr), 0);
    CHECK_REPORT();
}
