// 739. Daily Temperatures
// https://leetcode.com/problems/daily-temperatures/
//
// Fill in the method body, run `.\tools\run.ps1 739 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        // TODO: exercise 2's eviction loop over INDICES; at the moment index j is
        // popped by index i, day j's answer is known -- write it with exercise 3
        // >>>
        int n = (int)temperatures.size();
        vector<int> res(n, 0);
        stack<int> st;
        for (int i = 0; i < n; ++i) {
            while (!st.empty() && temperatures[st.top()] < temperatures[i]) {
                int j = st.top();
                st.pop();
                res[j] = i - j;
            }
            st.push(i);
        }
        return res;
        // <<<
        // STUB: return {};
    }
};

int main() {
    Solution s;
    vector<int> a = {73, 74, 75, 71, 69, 72, 76, 73};
    EXPECT_EQ(s.dailyTemperatures(a), vector<int>({1, 1, 4, 2, 1, 1, 0, 0}));
    vector<int> b = {30, 40, 50, 60};
    EXPECT_EQ(s.dailyTemperatures(b), vector<int>({1, 1, 1, 0}));
    vector<int> c = {30, 60, 90};
    EXPECT_EQ(s.dailyTemperatures(c), vector<int>({1, 1, 0}));
    vector<int> d = {90, 80, 70};
    EXPECT_EQ(s.dailyTemperatures(d), vector<int>({0, 0, 0}));
    vector<int> e = {70, 70, 71};
    EXPECT_EQ(s.dailyTemperatures(e), vector<int>({2, 1, 0}));
    vector<int> f = {50};
    EXPECT_EQ(s.dailyTemperatures(f), vector<int>({0}));
    CHECK_REPORT();
}
