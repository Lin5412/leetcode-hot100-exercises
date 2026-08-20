// Exercise 124-1  --  the two numbers a node computes
//
// Suppose you already know, for each child, the best sum obtainable by starting
// at that child and walking DOWNWARD. Call those two numbers leftGain and
// rightGain. A node then computes two different things out of them, and keeping
// them apart is the entire problem:
//
//   (1) what it can hand UP to its own parent
//       A path that continues into the parent may use at most ONE of the two
//       children -- going down both would fork, and a path never forks.
//
//   (2) the best path whose highest point is this node
//       That one may use BOTH children: left branch, up through the node, down
//       the right branch. It can never be extended upward, so it is only ever
//       compared against the running answer.
//
// In both cases a negative gain is worth taking zero of: attaching a branch
// whose total is negative only makes the sum smaller, so you drop it.
//
// TIPS
//   max(a, b)          the larger of two ints, from <algorithm>
//   max(0, x)          x if it is positive, otherwise 0 -- "drop the negative"
//   max(0, max(a, b))  nests fine
//   Both arguments of max must have the SAME type; max(0, someInt) is fine,
//   max(0L, someInt) is not.

#include "check.h"

// Task 1: how much may this node take from below, when the path it is part of
// still has to continue up to its parent?
//   bestBranch(2, 3)   -> 3
//   bestBranch(-1, -5) -> 0     (both branches hurt, take neither)
int bestBranch(int leftGain, int rightGain) {
    // TODO: the better of the two, but never worse than nothing
    // >>>
    return max(0, max(leftGain, rightGain));
    // <<<
    // STUB: return 0;
}

// Task 2: the sum of the best path that turns around at this node, i.e. that
// may descend into both children.
//   pathThroughTop(1, 2, 3)    -> 6
//   pathThroughTop(5, -2, -3)  -> 5     (both branches dropped)
int pathThroughTop(int val, int leftGain, int rightGain) {
    // TODO: the node itself plus whatever each side is worth, negatives dropped
    // >>>
    return val + max(0, leftGain) + max(0, rightGain);
    // <<<
    // STUB: return 0;
}

int main() {
    EXPECT_EQ(bestBranch(2, 3), 3);
    EXPECT_EQ(bestBranch(3, 2), 3);
    EXPECT_EQ(bestBranch(-1, -5), 0);
    EXPECT_EQ(bestBranch(0, -3), 0);
    EXPECT_EQ(bestBranch(9, 35), 35);

    EXPECT_EQ(pathThroughTop(1, 2, 3), 6);
    EXPECT_EQ(pathThroughTop(-10, 9, 35), 34);
    EXPECT_EQ(pathThroughTop(5, -2, -3), 5);
    EXPECT_EQ(pathThroughTop(-3, -1, -1), -3);
    EXPECT_EQ(pathThroughTop(20, 15, 7), 42);
    CHECK_REPORT();
}
