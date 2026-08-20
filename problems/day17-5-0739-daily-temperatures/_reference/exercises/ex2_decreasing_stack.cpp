// Exercise 739-2  --  keeping a stack decreasing (the monotonic stack)
//
// A "monotonic stack" is an ordinary stack plus one rule you enforce yourself
// right before every push: pop whatever would break the order.
//
//   for each x in v:
//       while (!st.empty() && st.top() < x) st.pop();   // x evicts the smaller ones
//       st.push(x);
//
// After the loop the stack is non-increasing from bottom to top. Nothing that
// mattered was lost: a value that got popped has a strictly bigger value to
// its right, so for anybody standing further right it can never again be the
// nearest bigger thing -- the value that evicted it is nearer and bigger.
//
// Note `<` and not `<=`: an equal value does not evict, so equal values pile
// up on the stack. Which of the two you want depends on the problem; problem
// 739 asks for a STRICTLY warmer day, so equal temperatures must not evict.
//
// TIPS
//   A stack cannot be read bottom-to-top, so drain it top-to-bottom and flip:
//       reverse(res.begin(), res.end());   // <algorithm>, in place, returns void
//   Everything else is exercise 1's API.

#include "check.h"

// Task: run the loop above over v and return what is left on the stack,
// listed from the BOTTOM up.
//   decreasingStack({73, 74, 75, 71, 69, 72, 76, 73}) -> [76, 73]
//   decreasingStack({30, 40, 50, 60})                 -> [60]
//   decreasingStack({5, 5, 5})                        -> [5, 5, 5]
vector<int> decreasingStack(const vector<int>& v) {
    // TODO: pop while the top is smaller than x, then push x
    // >>>
    stack<int> st;
    for (int x : v) {
        while (!st.empty() && st.top() < x) st.pop();
        st.push(x);
    }
    vector<int> res;
    while (!st.empty()) {
        res.push_back(st.top());
        st.pop();
    }
    reverse(res.begin(), res.end());
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(decreasingStack(vector<int>({73, 74, 75, 71, 69, 72, 76, 73})),
              vector<int>({76, 73}));
    EXPECT_EQ(decreasingStack(vector<int>({30, 40, 50, 60})), vector<int>({60}));
    EXPECT_EQ(decreasingStack(vector<int>({60, 50, 40, 30})),
              vector<int>({60, 50, 40, 30}));
    EXPECT_EQ(decreasingStack(vector<int>({5, 5, 5})), vector<int>({5, 5, 5}));
    EXPECT_EQ(decreasingStack(vector<int>({4})), vector<int>({4}));
    EXPECT_EQ(decreasingStack(vector<int>({})), vector<int>({}));
    CHECK_REPORT();
}
