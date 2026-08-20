// 239. Sliding Window Maximum
// https://leetcode.com/problems/sliding-window-maximum/
//
// Fill in the method body, run `.\tools\run.ps1 239 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        // TODO: one deque of indices; exercise 3 gives you both ends of the rule
        // >>>
        deque<int> idx;
        vector<int> res;
        int n = (int)nums.size();
        for (int i = 0; i < n; ++i) {
            while (!idx.empty() && nums[idx.back()] < nums[i]) idx.pop_back();
            idx.push_back(i);
            if (idx.front() <= i - k) idx.pop_front();
            if (i >= k - 1) res.push_back(nums[idx.front()]);
        }
        return res;
        // <<<
        // STUB: return {};
    }
};

int main() {
    Solution s;
    vector<int> a({1, 3, -1, -3, 5, 3, 6, 7});
    EXPECT_EQ(s.maxSlidingWindow(a, 3), vector<int>({3, 3, 5, 5, 6, 7}));
    EXPECT_EQ(s.maxSlidingWindow(a, 1), vector<int>({1, 3, -1, -3, 5, 3, 6, 7}));
    EXPECT_EQ(s.maxSlidingWindow(a, 8), vector<int>({7}));
    vector<int> b({1});
    EXPECT_EQ(s.maxSlidingWindow(b, 1), vector<int>({1}));
    vector<int> c({7, 2, 4});
    EXPECT_EQ(s.maxSlidingWindow(c, 2), vector<int>({7, 4}));
    vector<int> d({-7, -8, 7, 5, 7, 1, 6, 0});
    EXPECT_EQ(s.maxSlidingWindow(d, 4), vector<int>({7, 7, 7, 7, 7}));
    vector<int> e({9, 9, 9, 9});
    EXPECT_EQ(s.maxSlidingWindow(e, 2), vector<int>({9, 9, 9}));
    CHECK_REPORT();
}
