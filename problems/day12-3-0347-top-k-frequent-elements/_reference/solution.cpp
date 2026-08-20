// 347. Top K Frequent Elements
// https://leetcode.com/problems/top-k-frequent-elements/
//
// Fill in the method body, run `.\tools\run.ps1 347 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        // TODO: count with a map, then keep a min-heap of {count, value} pairs
        // that never holds more than k of them, exactly like problem 215.
        // >>>
        unordered_map<int, int> freq;
        for (int x : nums) ++freq[x];
        priority_queue<pair<int, int>, vector<pair<int, int>>,
                       greater<pair<int, int>>> pq;
        for (auto& [val, c] : freq) {
            pq.push({c, val});
            if ((int)pq.size() > k) pq.pop();
        }
        vector<int> res;
        while (!pq.empty()) {
            res.push_back(pq.top().second);
            pq.pop();
        }
        return res;
        // <<<
        // STUB: return {};
    }
};

int main() {
    Solution s;
    vector<int> a({1, 1, 1, 2, 2, 3});
    EXPECT_SET_EQ(s.topKFrequent(a, 2), vector<int>({1, 2}));
    vector<int> b({1});
    EXPECT_SET_EQ(s.topKFrequent(b, 1), vector<int>({1}));
    vector<int> c({1, 2, 1, 2, 1, 2, 3, 1, 3, 2});
    EXPECT_SET_EQ(s.topKFrequent(c, 2), vector<int>({1, 2}));
    vector<int> d({4, 4, 4, 5, 5, 6});
    EXPECT_SET_EQ(s.topKFrequent(d, 3), vector<int>({4, 5, 6}));
    vector<int> e({-1, -1, 0});
    EXPECT_SET_EQ(s.topKFrequent(e, 1), vector<int>({-1}));
    CHECK_REPORT();
}
