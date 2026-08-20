// Exercise 32-1  --  what "valid" means, on a whole string
//
// With only one kind of bracket, validity does not need a stack. Walk left to
// right keeping a counter: +1 for '(', -1 for ')'. Two conditions, and both are
// needed:
//
//     the counter never goes below 0     (no ')' without an open '(' before it)
//     the counter ends at exactly 0      (nothing left open)
//
// Drop the first condition and ")(" passes. Drop the second and "((" passes.
//
// The problem itself asks for the longest valid SUBSTRING, so this check alone
// does not solve it -- testing every substring with it would be O(n^3) and the
// input reaches 30000 characters. It is here because the definition has to be
// crisp before anything is built on it, and because the counter idea returns in
// the notes as a third solution.
//
// TIPS
//   int n = (int)s.size();
//   for (char c : s)                    range for, if you like it
//   The empty string is valid: the loop does not run and the counter is 0.
//   Do not name the counter `count`: std::count exists and `using namespace std;`
//   turns a missing type into an error message about overloaded functions.

#include "check.h"

// Task: is the WHOLE string a well-formed parentheses sequence?
//   isValidAll("()()")   -> true
//   isValidAll(")(")     -> false
//   isValidAll("(()")    -> false
bool isValidAll(const string& s) {
    // TODO: one counter, one early exit, one final test
    // >>>
    int balance = 0;
    for (char c : s) {
        if (c == '(') {
            ++balance;
        } else {
            --balance;
        }
        if (balance < 0) return false;
    }
    return balance == 0;
    // <<<
    // STUB: return false;
}

int main() {
    EXPECT_TRUE(isValidAll("()"));
    EXPECT_TRUE(isValidAll("(())"));
    EXPECT_TRUE(isValidAll("()()"));
    EXPECT_TRUE(isValidAll("(()())"));
    EXPECT_FALSE(isValidAll("(()"));
    EXPECT_FALSE(isValidAll(")("));
    EXPECT_FALSE(isValidAll("))(("));
    EXPECT_FALSE(isValidAll(")()())"));
    EXPECT_TRUE(isValidAll(""));
    CHECK_REPORT();
}
