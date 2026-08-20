// 104. Maximum Depth of Binary Tree
// https://leetcode.com/problems/maximum-depth-of-binary-tree/
//
// Fill in the method body, run `.\tools\run.ps1 104 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    int maxDepth(TreeNode* root) {
        // TODO: the shape of exercise 1, the combiner of exercise 2
        // >>>
        if (root == nullptr) return 0;
        return 1 + max(maxDepth(root->left), maxDepth(root->right));
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;
    TreeNode* t1 = buildTree({3, 9, 20, nullopt, nullopt, 15, 7});
    TreeNode* t2 = buildTree({1, nullopt, 2});
    TreeNode* t3 = buildTree({1, 2, 3, 4, nullopt, nullopt, nullopt, 5});
    EXPECT_EQ(s.maxDepth(t1), 3);
    EXPECT_EQ(s.maxDepth(t2), 2);
    EXPECT_EQ(s.maxDepth(t3), 4);
    EXPECT_EQ(s.maxDepth(nullptr), 0);
    freeTree(t1);
    freeTree(t2);
    freeTree(t3);
    CHECK_REPORT();
}
