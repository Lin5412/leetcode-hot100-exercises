// 98. Validate Binary Search Tree
// https://leetcode.com/problems/validate-binary-search-tree/
//
// Fill in the two bodies, run `.\tools\run.ps1 98 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode. The
// private helper goes with it.
//
// This is exercise 2 with one change: each recursive call narrows the interval,
// because everything in the left subtree must also stay below this node's value
// and everything in the right subtree must stay above it.

#include "check.h"

class Solution {
public:
    bool isValidBST(TreeNode* root) {
        // TODO: start with no bounds at all
        // >>>
        return check(root, LLONG_MIN, LLONG_MAX);
        // <<<
        // STUB: return false;
    }

private:
    bool check(TreeNode* node, long long lo, long long hi) {
        // TODO: reject, then recurse with a narrower interval on each side
        // >>>
        if (node == nullptr) return true;
        if (node->val <= lo || node->val >= hi) return false;
        return check(node->left, lo, node->val) && check(node->right, node->val, hi);
        // <<<
        // STUB: return false;
    }
};

int main() {
    Solution s;
    TreeNode* t1 = buildTree({2, 1, 3});
    EXPECT_TRUE(s.isValidBST(t1));

    TreeNode* t2 = buildTree({5, 1, 4, nullopt, nullopt, 3, 6});
    EXPECT_FALSE(s.isValidBST(t2));

    // The tree exercise 1 could not reject.
    TreeNode* t3 = buildTree({5, 4, 6, nullopt, nullopt, 3, 7});
    EXPECT_FALSE(s.isValidBST(t3));

    TreeNode* t4 = buildTree({4, 2, 6, 1, 3, 5, 7});
    EXPECT_TRUE(s.isValidBST(t4));

    TreeNode* t5 = buildTree({2, 2, 3});
    EXPECT_FALSE(s.isValidBST(t5));

    TreeNode* t6 = buildTree({INT_MIN});
    EXPECT_TRUE(s.isValidBST(t6));

    // The pair that breaks every solution using int bounds instead of long long.
    TreeNode* t7 = buildTree({INT_MAX, INT_MIN});
    EXPECT_TRUE(s.isValidBST(t7));

    TreeNode* t8 = buildTree({1});
    EXPECT_TRUE(s.isValidBST(t8));

    freeTree(t1);
    freeTree(t2);
    freeTree(t3);
    freeTree(t4);
    freeTree(t5);
    freeTree(t6);
    freeTree(t7);
    freeTree(t8);
    CHECK_REPORT();
}
