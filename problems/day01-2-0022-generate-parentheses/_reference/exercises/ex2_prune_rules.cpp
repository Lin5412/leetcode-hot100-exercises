// Exercise 22-2  --  turn the two rules of exercise 1 into pruning conditions
//
// Setting: we are building a bracket string one char at a time. So far we have
// written `open` opening brackets and `close` closing brackets, and the final
// string must contain exactly n of each.
//
// TIPS
//   Appending '(' is allowed only while we have not spent all n of them.
//   Appending ')' is allowed only while there is an unmatched '(' waiting,
//   i.e. while fewer brackets have been closed than opened. Note this is the
//   "balance never goes negative" rule of exercise 1, checked one step earlier:
//   instead of writing a bad char and detecting it later, we never write it.
//
//   Each function is a single comparison. No loop, no recursion.
//   An unused parameter is fine, it is there to keep the two signatures alike.

#include "check.h"

// Task 1: may we append '(' ?
bool canAddOpen(int open, int close, int n) {
    (void)close;
    // TODO: one comparison
    // >>>
    return open < n;
    // <<<
    // STUB: return false;
}

// Task 2: may we append ')' ?
bool canAddClose(int open, int close, int n) {
    (void)n;
    // TODO: one comparison
    // >>>
    return close < open;
    // <<<
    // STUB: return false;
}

int main() {
    EXPECT_TRUE(canAddOpen(0, 0, 3));
    EXPECT_TRUE(canAddOpen(2, 1, 3));
    EXPECT_FALSE(canAddOpen(3, 1, 3));
    EXPECT_FALSE(canAddClose(0, 0, 3));
    EXPECT_TRUE(canAddClose(1, 0, 3));
    EXPECT_FALSE(canAddClose(2, 2, 3));
    CHECK_REPORT();
}
