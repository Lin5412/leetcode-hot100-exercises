// 105. Construct Binary Tree from Preorder and Inorder Traversal
// https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/
//
// Fill in the method body, run `.\tools\run.ps1 105 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        // TODO: exercise 3 splits once, exercise 2 makes the node, recursion does the rest
        // >>>
        if (preorder.empty()) return nullptr;
        int rootVal = preorder[0];
        int k = 0;
        while (inorder[k] != rootVal) ++k;
        vector<int> preLeft(preorder.begin() + 1, preorder.begin() + 1 + k);
        vector<int> inLeft(inorder.begin(), inorder.begin() + k);
        vector<int> preRight(preorder.begin() + 1 + k, preorder.end());
        vector<int> inRight(inorder.begin() + k + 1, inorder.end());
        TreeNode* root = new TreeNode(rootVal);
        root->left = buildTree(preLeft, inLeft);
        root->right = buildTree(preRight, inRight);
        return root;
        // <<<
        // STUB: return nullptr;
    }
};

int main() {
    Solution s;
    vector<int> pre1({3, 9, 20, 15, 7});
    vector<int> in1({9, 3, 15, 20, 7});
    TreeNode* t1 = s.buildTree(pre1, in1);
    EXPECT_EQ(treeToVector(t1),
              vector<optional<int>>({3, 9, 20, nullopt, nullopt, 15, 7}));

    vector<int> pre2({-1});
    vector<int> in2({-1});
    TreeNode* t2 = s.buildTree(pre2, in2);
    EXPECT_EQ(treeToVector(t2), vector<optional<int>>({-1}));

    vector<int> pre3({1, 2, 3});
    vector<int> in3({3, 2, 1});
    TreeNode* t3 = s.buildTree(pre3, in3);
    EXPECT_EQ(treeToVector(t3),
              vector<optional<int>>({1, 2, nullopt, 3}));

    vector<int> pre4({1, 2, 4, 5, 3});
    vector<int> in4({4, 2, 5, 1, 3});
    TreeNode* t4 = s.buildTree(pre4, in4);
    EXPECT_EQ(treeToVector(t4),
              vector<optional<int>>({1, 2, 3, 4, 5}));

    freeTree(t1);
    freeTree(t2);
    freeTree(t3);
    freeTree(t4);
    CHECK_REPORT();
}
