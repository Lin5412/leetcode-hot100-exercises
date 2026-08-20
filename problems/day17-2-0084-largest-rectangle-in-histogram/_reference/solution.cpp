// 84. Largest Rectangle in Histogram
// https://leetcode.com/problems/largest-rectangle-in-histogram/
//
// Fill in the method body, run `.\tools\run.ps1 84 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        // TODO: exercise 2 forwards, exercise 2 mirrored, then exercise 3's formula
        // >>>
        int n = (int)heights.size();
        vector<int> left(n, -1);
        vector<int> right(n, n);
        stack<int> st;
        for (int i = 0; i < n; ++i) {
            while (!st.empty() && heights[st.top()] >= heights[i]) st.pop();
            if (!st.empty()) left[i] = st.top();
            st.push(i);
        }
        while (!st.empty()) st.pop();
        for (int i = n - 1; i >= 0; --i) {
            while (!st.empty() && heights[st.top()] >= heights[i]) st.pop();
            if (!st.empty()) right[i] = st.top();
            st.push(i);
        }
        int best = 0;
        for (int i = 0; i < n; ++i) {
            int area = heights[i] * (right[i] - left[i] - 1);
            if (area > best) best = area;
        }
        return best;
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;
    vector<int> a({2, 1, 5, 6, 2, 3});
    EXPECT_EQ(s.largestRectangleArea(a), 10);
    vector<int> b({2, 4});
    EXPECT_EQ(s.largestRectangleArea(b), 4);
    vector<int> c({5});
    EXPECT_EQ(s.largestRectangleArea(c), 5);
    vector<int> d({2, 2, 2});
    EXPECT_EQ(s.largestRectangleArea(d), 6);
    vector<int> e({0, 9});
    EXPECT_EQ(s.largestRectangleArea(e), 9);
    vector<int> f({4, 2, 0, 3, 2, 5});
    EXPECT_EQ(s.largestRectangleArea(f), 6);
    vector<int> g({1, 2, 3, 4, 5});
    EXPECT_EQ(s.largestRectangleArea(g), 9);
    vector<int> h({0});
    EXPECT_EQ(s.largestRectangleArea(h), 0);
    CHECK_REPORT();
}
