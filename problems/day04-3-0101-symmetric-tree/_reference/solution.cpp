// 101. Symmetric Tree
// https://leetcode.com/problems/symmetric-tree/
//
// Fill in the two bodies, run `.\tools\run.ps1 101 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode. The
// private helper goes with it.
//
// The helper is exercise 1 with the two recursive calls crossed over. Work out on
// paper which child of a has to be compared with which child of b before you
// write it.

#include "check.h"

class Solution {
public:
    bool isSymmetric(TreeNode* root) {
        // TODO: an empty tree is symmetric; otherwise compare the two subtrees
        // >>>
        if (root == nullptr) return true;
        return isMirror(root->left, root->right);
        // <<<
        // STUB: return false;
    }

private:
    bool isMirror(TreeNode* a, TreeNode* b) {
        // TODO: exercise 1's three base cases, then the crossed recursion
        // >>>
        if (a == nullptr && b == nullptr) return true;
        if (a == nullptr || b == nullptr) return false;
        if (a->val != b->val) return false;
        return isMirror(a->left, b->right) && isMirror(a->right, b->left);
        // <<<
        // STUB: return false;
    }
};

int main() {
    Solution s;
    TreeNode* t1 = buildTree({1, 2, 2, 3, 4, 4, 3});
    EXPECT_TRUE(s.isSymmetric(t1));

    TreeNode* t2 = buildTree({1, 2, 2, nullopt, 3, nullopt, 3});
    EXPECT_FALSE(s.isSymmetric(t2));

    TreeNode* t3 = buildTree({1});
    EXPECT_TRUE(s.isSymmetric(t3));

    // Mirrored shape, mismatched values.
    TreeNode* t4 = buildTree({1, 2, 3});
    EXPECT_FALSE(s.isSymmetric(t4));

    // Matching values, mismatched shape: both 3s hang on the left.
    TreeNode* t5 = buildTree({1, 2, 2, 3, nullopt, 3});
    EXPECT_FALSE(s.isSymmetric(t5));

    TreeNode* t6 = buildTree({2, 3, 3, 4, 5, 5, 4});
    EXPECT_TRUE(s.isSymmetric(t6));

    EXPECT_TRUE(s.isSymmetric(nullptr));

    freeTree(t1);
    freeTree(t2);
    freeTree(t3);
    freeTree(t4);
    freeTree(t5);
    freeTree(t6);
    CHECK_REPORT();
}
