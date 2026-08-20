// Exercise 20-2  --  when is a stack actually needed?
//
// With ONE kind of bracket you do not need a stack at all. A single counter
// holding "how many opens are still unclosed" is enough, and the two ways to be
// invalid are exactly the two ways that counter can go wrong:
//
//   ")("   -- the counter goes negative: a close arrived with nothing open
//   "(()"  -- the counter ends non-zero: something was opened and never closed
//
// A counter works here because every open bracket is interchangeable: when a
// ')' arrives there is only one possible thing it could be closing. The real
// problem has three kinds, so you must remember WHICH bracket was opened and in
// what order -- that is a stack, and that is the whole reason #20 needs one.
// Note that a counter of each of the three kinds would still accept "([)]", so
// counting is not repairable; the order is the information you need.
//
// TIPS
//   int depth = 0;                 how many '(' are still unclosed
//   for (char c : s) { ... }       range-for over a string
//   if (depth < 0) return false;   check right after the decrement
//   return depth == 0;             the final verdict

#include "check.h"

// Task: is s a balanced string of '(' and ')' only?
//   isValidRound("(())") -> true
//   isValidRound(")(")   -> false
//   isValidRound("(()")  -> false
//   isValidRound("")     -> true
bool isValidRound(const string& s) {
    // TODO: one counter, one negativity check inside, one zero check at the end
    // >>>
    int depth = 0;
    for (char c : s) {
        if (c == '(') {
            depth += 1;
        } else {
            depth -= 1;
            if (depth < 0) return false;
        }
    }
    return depth == 0;
    // <<<
    // STUB: return true;
}

int main() {
    EXPECT_FALSE(isValidRound(")("));
    EXPECT_FALSE(isValidRound("(()"));
    EXPECT_FALSE(isValidRound("())("));
    EXPECT_FALSE(isValidRound(")"));
    EXPECT_TRUE(isValidRound("(())"));
    EXPECT_TRUE(isValidRound("()()"));
    EXPECT_TRUE(isValidRound(""));
    EXPECT_TRUE(isValidRound("((()))"));
    CHECK_REPORT();
}
