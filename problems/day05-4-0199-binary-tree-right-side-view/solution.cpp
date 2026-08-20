// 199. Binary Tree Right Side View
// https://leetcode.com/problems/binary-tree-right-side-view/
//
// Fill in the method body, run `.\tools\run.ps1 199 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    vector<int> rightSideView(TreeNode* root) {
        // TODO: exercise 2's order, exercise 1's "first time I reach this depth" test
        return {};
    }
};

int main() {
    Solution s;
    TreeNode* t1 = buildTree({1, 2, 3, nullopt, 5, nullopt, 4});
    TreeNode* t2 = buildTree({1, 2, 3, 4, nullopt, nullopt, nullopt, 5});
    TreeNode* t3 = buildTree({1, nullopt, 3});
    TreeNode* t4 = buildTree({3, 9, 20, nullopt, nullopt, 15, 7});
    EXPECT_EQ(s.rightSideView(t1), vector<int>({1, 3, 4}));
    EXPECT_EQ(s.rightSideView(t2), vector<int>({1, 3, 4, 5}));
    EXPECT_EQ(s.rightSideView(t3), vector<int>({1, 3}));
    EXPECT_EQ(s.rightSideView(t4), vector<int>({3, 20, 7}));
    EXPECT_EQ(s.rightSideView(nullptr), vector<int>({}));
    freeTree(t1);
    freeTree(t2);
    freeTree(t3);
    freeTree(t4);
    CHECK_REPORT();
}
