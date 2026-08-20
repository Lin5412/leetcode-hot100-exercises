// Exercise 20-1  --  std::stack
//
// You wrote a stack in CS225, so nothing here is new except the names.
//
// TIPS
//   stack<char> st;            an empty stack of char (stack<int> for ints)
//   st.push(x);                push
//   st.pop();                  pop -- returns NOTHING, it is a void function
//   st.top()                   read the top element, does not remove it
//   st.empty(), st.size()      emptiness / size
//
// The one habit to build: reading and removing is two statements.
//
//     char c = st.top();
//     st.pop();
//
// `char c = st.pop();` does not compile, and st.top() / st.pop() on an empty
// stack is undefined behaviour, not an exception. Guard with !st.empty().

#include "check.h"

// Task 1: reverse s by pushing every char and popping them back out.
//   reverseWithStack("abc") -> "cba"
//   reverseWithStack("")    -> ""
string reverseWithStack(const string& s) {
    // TODO: push the whole string, then drain the stack into the result
    // >>>
    stack<char> st;
    for (char c : s) st.push(c);
    string res;
    while (!st.empty()) {
        res.push_back(st.top());
        st.pop();
    }
    return res;
    // <<<
    // STUB: return s;
}

// Task 2: push every value of v, pop k of them off the top, return the sum of
// what is still on the stack. Popping more than there is must give 0, not crash.
//   sumAfterPops({1, 2, 3, 4}, 2) -> 3     (4 and 3 popped, 1 + 2 left)
//   sumAfterPops({1, 2}, 9)       -> 0
int sumAfterPops(const vector<int>& v, int k) {
    // TODO: push all, pop k times with an empty() guard, then drain and add up
    // >>>
    stack<int> st;
    for (int x : v) st.push(x);
    for (int i = 0; i < k && !st.empty(); ++i) st.pop();
    int total = 0;
    while (!st.empty()) {
        total += st.top();
        st.pop();
    }
    return total;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(reverseWithStack("abc"), string("cba"));
    EXPECT_EQ(reverseWithStack("ab"), string("ba"));
    EXPECT_EQ(reverseWithStack("x"), string("x"));
    EXPECT_EQ(reverseWithStack(""), string(""));
    EXPECT_EQ(sumAfterPops(vector<int>({1, 2, 3, 4}), 2), 3);
    EXPECT_EQ(sumAfterPops(vector<int>({1, 2, 3, 4}), 0), 10);
    EXPECT_EQ(sumAfterPops(vector<int>({1, 2}), 9), 0);
    CHECK_REPORT();
}
