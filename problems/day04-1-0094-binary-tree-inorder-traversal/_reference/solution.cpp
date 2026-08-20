// 94. Binary Tree Inorder Traversal
// https://leetcode.com/problems/binary-tree-inorder-traversal/
//
// Fill in the two bodies, run `.\tools\run.ps1 94 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode. The
// private helper goes with it.

#include "check.h"

class Solution {
public:
    vector<int> inorderTraversal(TreeNode* root) {
        // TODO: make the accumulator, hand it to the helper, return it
        // >>>
        vector<int> res;
        walk(root, res);
        return res;
        // <<<
        // STUB: return {};
    }

private:
    void walk(TreeNode* node, vector<int>& out) {
        // TODO: left subtree, then this node, then right subtree
        // >>>
        if (node == nullptr) return;
        walk(node->left, out);
        out.push_back(node->val);
        walk(node->right, out);
        // <<<
    }
};

int main() {
    Solution s;
    TreeNode* t1 = buildTree({1, nullopt, 2, 3});
    EXPECT_EQ(s.inorderTraversal(t1), vector<int>({1, 3, 2}));

    TreeNode* t2 = buildTree({1, 2, 3, 4, 5, nullopt, 8, nullopt, nullopt, 6, 7, 9});
    EXPECT_EQ(s.inorderTraversal(t2), vector<int>({4, 2, 6, 5, 7, 1, 3, 9, 8}));

    TreeNode* t3 = buildTree({1});
    EXPECT_EQ(s.inorderTraversal(t3), vector<int>({1}));

    TreeNode* t4 = buildTree({4, 2, 6, 1, 3, 5, 7});
    EXPECT_EQ(s.inorderTraversal(t4), vector<int>({1, 2, 3, 4, 5, 6, 7}));

    EXPECT_EQ(s.inorderTraversal(nullptr), vector<int>({}));

    freeTree(t1);
    freeTree(t2);
    freeTree(t3);
    freeTree(t4);
    CHECK_REPORT();
}
