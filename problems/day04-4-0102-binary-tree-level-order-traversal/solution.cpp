// 102. Binary Tree Level Order Traversal
// https://leetcode.com/problems/binary-tree-level-order-traversal/
//
// Fill in the method body, run `.\tools\run.ps1 102 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    vector<vector<int>> levelOrder(TreeNode* root) {
        // TODO: exercise 1 gives you the queue walk, exercise 2 gives you the level cut
        return {};
    }
};

int main() {
    Solution s;
    TreeNode* t1 = buildTree({3, 9, 20, nullopt, nullopt, 15, 7});
    TreeNode* t2 = buildTree({1});
    TreeNode* t3 = buildTree({1, 2, 3, 4, nullopt, nullopt, nullopt, 5});
    EXPECT_EQ(s.levelOrder(t1),
              vector<vector<int>>({{3}, {9, 20}, {15, 7}}));
    EXPECT_EQ(s.levelOrder(t2), vector<vector<int>>({{1}}));
    EXPECT_EQ(s.levelOrder(t3),
              vector<vector<int>>({{1}, {2, 3}, {4}, {5}}));
    EXPECT_EQ(s.levelOrder(nullptr), vector<vector<int>>({}));
    freeTree(t1);
    freeTree(t2);
    freeTree(t3);
    CHECK_REPORT();
}
