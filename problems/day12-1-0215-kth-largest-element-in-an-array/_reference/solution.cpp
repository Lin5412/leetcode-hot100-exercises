// 215. Kth Largest Element in an Array
// https://leetcode.com/problems/kth-largest-element-in-an-array/
//
// Fill in the method body, run `.\tools\run.ps1 215 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        // TODO: keep a min-heap that never holds more than k elements. Whatever
        // survives in it is the k largest, and its top is the smallest of those.
        // >>>
        priority_queue<int, vector<int>, greater<int>> pq;
        for (int x : nums) {
            pq.push(x);
            if ((int)pq.size() > k) pq.pop();
        }
        return pq.top();
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;
    vector<int> a({3, 2, 1, 5, 6, 4});
    EXPECT_EQ(s.findKthLargest(a, 2), 5);
    vector<int> b({3, 2, 3, 1, 2, 4, 5, 5, 6});
    EXPECT_EQ(s.findKthLargest(b, 4), 4);
    vector<int> c({1});
    EXPECT_EQ(s.findKthLargest(c, 1), 1);
    vector<int> d({7, 7, 7});
    EXPECT_EQ(s.findKthLargest(d, 3), 7);
    vector<int> e({-1, -5, -3});
    EXPECT_EQ(s.findKthLargest(e, 3), -5);
    CHECK_REPORT();
}
