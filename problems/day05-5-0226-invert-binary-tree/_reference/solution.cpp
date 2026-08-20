// 226. Invert Binary Tree
// https://leetcode.com/problems/invert-binary-tree/
//
// Fill in the method body, run `.\tools\run.ps1 226 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    TreeNode* invertTree(TreeNode* root) {
        // TODO: exercise 2's walk, doing exercise 1's swap at every node
        // >>>
        if (root == nullptr) return nullptr;
        swap(root->left, root->right);
        invertTree(root->left);
        invertTree(root->right);
        return root;
        // <<<
        // STUB: return root;
    }
};

int main() {
    Solution s;

    TreeNode* wide = buildTree({4, 2, 7, 1, 3, 6, 9});
    EXPECT_EQ(treeToVector(s.invertTree(wide)),
              vector<optional<int>>({4, 7, 2, 9, 6, 3, 1}));

    TreeNode* small = buildTree({2, 1, 3});
    EXPECT_EQ(treeToVector(s.invertTree(small)), vector<optional<int>>({2, 3, 1}));

    TreeNode* empty = buildTree({});
    EXPECT_EQ(treeToVector(s.invertTree(empty)), vector<optional<int>>({}));

    TreeNode* skewed = buildTree({1, 2, nullopt, 3});
    EXPECT_EQ(treeToVector(s.invertTree(skewed)),
              vector<optional<int>>({1, nullopt, 2, nullopt, 3}));

    freeTree(wide);
    freeTree(small);
    freeTree(skewed);
    CHECK_REPORT();
}
