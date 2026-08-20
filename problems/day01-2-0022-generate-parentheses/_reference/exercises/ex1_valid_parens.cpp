// Exercise 22-1  --  decide whether a bracket string is well formed
//
// This exercise exists to make you discover the two rules that the real problem
// turns into pruning conditions.
//
// TIPS
//   Walk the string left to right holding one integer, the running balance
//   (number of '(' seen minus number of ')' seen).
//     - '(' makes it go up by 1, ')' makes it go down by 1.
//     - The moment the balance becomes negative the string is already dead:
//       a ')' appeared with no '(' waiting for it. Return false right there.
//     - At the very end the balance must be exactly 0, otherwise some '(' was
//       never closed.
//   Syntax you need: for (char c : s), if (c == '(') ..., int balance = 0;
//
// Remember these two rules. In the real problem they become
//   "you may still open"  and  "you may still close".

#include "check.h"

// Task: is s a well formed bracket string?
//   isValidParens("(())") -> true
//   isValidParens(")(")   -> false
//   isValidParens("(")    -> false
//   isValidParens("")     -> true
bool isValidParens(const string& s) {
    // TODO: one counter, one pass
    // >>>
    int balance = 0;
    for (char c : s) {
        balance += (c == '(') ? 1 : -1;
        if (balance < 0) return false;
    }
    return balance == 0;
    // <<<
    // STUB: return false;
}

int main() {
    EXPECT_TRUE(isValidParens("(())"));
    EXPECT_TRUE(isValidParens("()()"));
    EXPECT_TRUE(isValidParens(""));
    EXPECT_FALSE(isValidParens(")("));
    EXPECT_FALSE(isValidParens("("));
    EXPECT_FALSE(isValidParens("())"));
    CHECK_REPORT();
}
