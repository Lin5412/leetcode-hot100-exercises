// 169. Majority Element
// https://leetcode.com/problems/majority-element/
//
// Fill in the method body, run `.\tools\run.ps1 169 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    int majorityElement(vector<int>& nums) {
        // TODO: exercise 2 is the whole answer; the statement guarantees the winner exists
        // >>>
        int cand = 0;
        int votes = 0;
        for (int x : nums) {
            if (votes == 0) {
                cand = x;
                votes = 1;
            } else if (x == cand) {
                ++votes;
            } else {
                --votes;
            }
        }
        return cand;
        // <<<
        // STUB: return 0;
    }
};

int main() {
    Solution s;
    // The LeetCode signature takes `vector<int>&`, a non-const reference, so every
    // argument has to be a named variable: a temporary cannot bind to it.
    vector<int> a = {3, 2, 3};
    EXPECT_EQ(s.majorityElement(a), 3);
    vector<int> b = {2, 2, 1, 1, 1, 2, 2};
    EXPECT_EQ(s.majorityElement(b), 2);
    vector<int> c = {1};
    EXPECT_EQ(s.majorityElement(c), 1);
    vector<int> d = {6, 5, 5};
    EXPECT_EQ(s.majorityElement(d), 5);
    vector<int> e = {1, 2, 3, 3, 3, 3, 3};
    EXPECT_EQ(s.majorityElement(e), 3);
    vector<int> f = {-1, -1, -1, 4, 5};
    EXPECT_EQ(s.majorityElement(f), -1);
    CHECK_REPORT();
}
