// Exercise 84-2  --  the monotonic stack, and why it holds indices
//
// For each bar i, find the nearest bar to its LEFT that is strictly shorter.
// Scanning left from every i is O(n^2) again; one stack does it in O(n):
//
//     for i = 0 .. n-1:
//         while the stack is not empty and heights[st.top()] >= heights[i]:
//             st.pop()                       // too tall to ever be i's answer,
//                                            // and too far left for anyone after i
//         res[i] = st.empty() ? -1 : st.top()
//         st.push(i)
//
// The stack therefore always holds a strictly increasing run of heights -- that
// is what "monotonic stack" means. Each index is pushed once and popped once, so
// the whole loop is O(n) even though it contains a while.
//
// Store INDICES, not heights. The value alone cannot tell you the distance, and
// distance is exactly what #84 needs to turn a height into an area. Read the
// value back through the index whenever you need it: heights[st.top()].
//
// TIPS
//   stack<int> st;                 st.push(i);  st.pop();  st.top();  st.empty();
//   vector<int> res(n, -1);        n slots preset to the "nothing found" answer
//   heights[st.top()]              the height of the bar the top index points at
//   st.empty() ? -1 : st.top()     the ternary is fine here, or write an if
//   The pop test is >=, not >: an equally tall bar is not strictly shorter, so
//   it is not an answer either.

#include "check.h"

// Task: prevSmaller[i] = the largest j < i with heights[j] < heights[i], or -1
// if there is none.
//   prevSmaller({2, 1, 5, 6, 2, 3}) -> [-1, -1, 1, 2, 1, 4]
//   prevSmaller({2, 2})             -> [-1, -1]
vector<int> prevSmaller(const vector<int>& heights) {
    // TODO: one pass, one stack of indices
    // >>>
    int n = (int)heights.size();
    vector<int> res(n, -1);
    stack<int> st;
    for (int i = 0; i < n; ++i) {
        while (!st.empty() && heights[st.top()] >= heights[i]) st.pop();
        if (!st.empty()) res[i] = st.top();
        st.push(i);
    }
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(prevSmaller(vector<int>({2, 1, 5, 6, 2, 3})),
              vector<int>({-1, -1, 1, 2, 1, 4}));
    EXPECT_EQ(prevSmaller(vector<int>({2, 2})), vector<int>({-1, -1}));
    EXPECT_EQ(prevSmaller(vector<int>({1, 2, 3})), vector<int>({-1, 0, 1}));
    EXPECT_EQ(prevSmaller(vector<int>({3, 2, 1})), vector<int>({-1, -1, -1}));
    EXPECT_EQ(prevSmaller(vector<int>({5})), vector<int>({-1}));
    EXPECT_EQ(prevSmaller(vector<int>({2, 4})), vector<int>({-1, 0}));
    CHECK_REPORT();
}
