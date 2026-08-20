// Exercise 32-2  --  pairing the brackets with a stack of INDICES
//
// The counter from exercise 1 says whether a string is valid but forgets where
// things happened. Keep a stack of the positions of the still-unmatched '('
// instead, and every ')' can be paired with a concrete index:
//
//     s[i] == '('                    push i
//     s[i] == ')' and stack not empty   the top is its partner: mark both, pop
//     s[i] == ')' and stack empty       this ')' can never be matched, skip it
//
// Whatever is left on the stack at the end are '(' that never found a partner.
// The output here is one flag per position: 1 if that character belongs to a
// matched pair, 0 otherwise. For ")()())" that is [0,1,1,1,1,0].
//
// This is the STL half of #32. The container is std::stack, which you
// know as a structure but have probably never called:
//
// TIPS
//   stack<int> st;              declare; <stack> comes with check.h
//   st.push(i);                 put an index on top
//   st.top()                    look at the top WITHOUT removing it
//   st.pop();                   remove the top and return NOTHING
//   st.empty()                  true when nothing is left; ALWAYS test this
//                               before top() or pop(), they do not check
//   vector<int> flag(n, 0);     the result, all zeros to begin with
//   Note the split between top() and pop(): read the value first, store it if
//   you need it, then pop. `int j = st.pop();` does not compile.

#include "check.h"

// Task: mark every position that belongs to a matched pair of brackets.
//   matchedFlags("(()")    -> [0, 1, 1]
//   matchedFlags(")()())") -> [0, 1, 1, 1, 1, 0]
vector<int> matchedFlags(const string& s) {
    // TODO: push the '(' positions, pair each ')' with the top
    // >>>
    int n = (int)s.size();
    vector<int> flag(n, 0);
    stack<int> st;
    for (int i = 0; i < n; ++i) {
        if (s[i] == '(') {
            st.push(i);
        } else if (!st.empty()) {
            flag[st.top()] = 1;
            st.pop();
            flag[i] = 1;
        }
    }
    return flag;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(matchedFlags("()"), vector<int>({1, 1}));
    EXPECT_EQ(matchedFlags("(()"), vector<int>({0, 1, 1}));
    EXPECT_EQ(matchedFlags(")()())"), vector<int>({0, 1, 1, 1, 1, 0}));
    EXPECT_EQ(matchedFlags("()(()"), vector<int>({1, 1, 0, 1, 1}));
    EXPECT_EQ(matchedFlags("))(("), vector<int>({0, 0, 0, 0}));
    EXPECT_EQ(matchedFlags("(())"), vector<int>({1, 1, 1, 1}));
    EXPECT_EQ(matchedFlags(""), vector<int>());
    CHECK_REPORT();
}
