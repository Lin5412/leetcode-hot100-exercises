// 236. Lowest Common Ancestor of a Binary Tree
// https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree/
//
// Fill in the method body, run `.\tools\run.ps1 236 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// This is exercise 2 with one line added. Keep the same three-step shape:
//   ask the left subtree, ask the right subtree, then decide.
// The only new rule: a node that gets a non-null answer from BOTH sides is the
// answer itself, because p and q are then on opposite sides of it.

#include "check.h"

class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        // TODO: base case, both recursive calls, then the both-sides rule
        // >>>
        if (root == nullptr || root == p || root == q) return root;
        TreeNode* fromLeft = lowestCommonAncestor(root->left, p, q);
        TreeNode* fromRight = lowestCommonAncestor(root->right, p, q);
        if (fromLeft != nullptr && fromRight != nullptr) return root;
        if (fromLeft != nullptr) return fromLeft;
        return fromRight;
        // <<<
        // STUB: return nullptr;
    }
};

int main() {
    Solution s;

    TreeNode* root = buildTree({3, 5, 1, 6, 2, 0, 8, nullopt, nullopt, 7, 4});
    TreeNode* five = root->left;
    TreeNode* one = root->right;
    TreeNode* six = five->left;
    TreeNode* two = five->right;
    TreeNode* seven = two->left;
    TreeNode* four = two->right;
    TreeNode* eight = one->right;

    EXPECT_EQ(s.lowestCommonAncestor(root, five, one), root);
    EXPECT_EQ(s.lowestCommonAncestor(root, five, four), five);
    EXPECT_EQ(s.lowestCommonAncestor(root, seven, four), two);
    EXPECT_EQ(s.lowestCommonAncestor(root, six, eight), root);
    EXPECT_EQ(s.lowestCommonAncestor(root, seven, six), five);
    EXPECT_EQ(s.lowestCommonAncestor(five, seven, four), two);

    TreeNode* pair2 = buildTree({1, 2});
    EXPECT_EQ(s.lowestCommonAncestor(pair2, pair2, pair2->left), pair2);

    freeTree(root);
    freeTree(pair2);
    CHECK_REPORT();
}
