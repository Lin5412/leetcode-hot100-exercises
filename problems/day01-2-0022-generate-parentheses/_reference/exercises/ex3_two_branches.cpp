// Exercise 22-3  --  a recursion with two fixed branches
//
// In exercise 17-3 each level looped over a group of chars. Here each level has
// exactly two choices, so the loop disappears and becomes two blocks:
//
//   dfs():
//       if cur.size() == len:  record a copy of cur; return
//       cur.push_back('(');  dfs();  cur.pop_back();
//       cur.push_back(')');  dfs();  cur.pop_back();
//
// TIPS
//   Same skeleton as exercise 17-3: choose, explore, un-choose.
//   cur.size() returns size_t; compare with (int)cur.size() == len to avoid a
//   signed / unsigned warning.
//   Recursive lambda reminder:
//       function<void()> dfs = [&]() { ... dfs(); ... };
//
// No pruning here on purpose: this exercise produces all 2^len strings, valid or
// not. The real problem is exactly this file with exercise 2's two conditions
// wrapped around the two blocks.

#include "check.h"

// Task: every string of length len made of '(' and ')', '(' branch first.
//   allBracketStrings(1) -> ["(", ")"]
//   allBracketStrings(2) -> ["((", "()", ")(", "))"]
vector<string> allBracketStrings(int len) {
    // TODO: two branches per level
    // >>>
    vector<string> res;
    string cur;
    function<void()> dfs = [&]() {
        if ((int)cur.size() == len) {
            res.push_back(cur);
            return;
        }
        cur.push_back('(');
        dfs();
        cur.pop_back();
        cur.push_back(')');
        dfs();
        cur.pop_back();
    };
    dfs();
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(allBracketStrings(1), vector<string>({"(", ")"}));
    EXPECT_EQ(allBracketStrings(2), vector<string>({"((", "()", ")(", "))"}));
    EXPECT_EQ(allBracketStrings(3),
              vector<string>({"(((", "(()", "()(", "())",
                              ")((", ")()", "))(", ")))"}));
    CHECK_REPORT();
}
