// Exercise 739-1  --  stack<int>, and why it holds indices instead of values
//
// TIPS
//   stack<int> st;      an empty stack of ints  (check.h already includes it)
//   st.push(x);         put x on top
//   st.top()            read the top value -- it does NOT remove it
//   st.pop();           remove the top value -- it returns nothing!
//   st.empty()          true when nothing is on it
//   st.size()           how many values are on it
//
//   Reading and removing are two separate calls:
//       int x = st.top();
//       st.pop();
//   top() or pop() on an empty stack is undefined behaviour, so every loop
//   that pops must test emptiness FIRST, and in this exact order:
//       while (!st.empty() && <some condition on st.top()>) { ... }
//   && stops at the first false, so st.top() is never reached when the stack
//   is empty. Swapping the two halves crashes.
//
// In this problem the stack stores INDICES, never temperatures. From an index
// you can always get the value back with temps[i], but from a value you can
// never get the index back -- and the answer is a distance between indices.

#include "check.h"

// Task 1: push every element of v, then pop them all into a vector.
//   drainReversed({1, 2, 3}) -> [3, 2, 1]
//   drainReversed({})        -> []
vector<int> drainReversed(const vector<int>& v) {
    // TODO: push all of v, then drain the stack into res
    // >>>
    stack<int> st;
    for (int x : v) st.push(x);
    vector<int> res;
    while (!st.empty()) {
        res.push_back(st.top());
        st.pop();
    }
    return res;
    // <<<
    // STUB: return {};
}

// Task 2: `idx` holds indices into `v`, in the order they should be pushed.
// Push them, then drain the stack reporting the VALUE each index points at.
//   valuesFromTop({10, 20, 30}, {0, 2}) -> [30, 10]
//   valuesFromTop({10, 20, 30}, {})     -> []
vector<int> valuesFromTop(const vector<int>& v, const vector<int>& idx) {
    // TODO: same drain as task 1, but record v[st.top()] instead of st.top()
    // >>>
    stack<int> st;
    for (int i : idx) st.push(i);
    vector<int> res;
    while (!st.empty()) {
        res.push_back(v[st.top()]);
        st.pop();
    }
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(drainReversed(vector<int>({1, 2, 3})), vector<int>({3, 2, 1}));
    EXPECT_EQ(drainReversed(vector<int>({7})), vector<int>({7}));
    EXPECT_EQ(drainReversed(vector<int>({})), vector<int>({}));
    EXPECT_EQ(valuesFromTop(vector<int>({10, 20, 30}), vector<int>({0, 2})),
              vector<int>({30, 10}));
    EXPECT_EQ(valuesFromTop(vector<int>({10, 20, 30}), vector<int>({1, 1, 0})),
              vector<int>({10, 20, 20}));
    EXPECT_EQ(valuesFromTop(vector<int>({10, 20, 30}), vector<int>({})),
              vector<int>({}));
    CHECK_REPORT();
}
