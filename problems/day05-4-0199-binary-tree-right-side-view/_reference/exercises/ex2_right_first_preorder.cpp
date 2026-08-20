// Exercise 199-2  --  a preorder walk that goes right before left
//
// Nothing forces a DFS to visit the left child first. Swapping the two
// recursive calls gives a walk that reaches every depth through its RIGHTMOST
// node first, which is exactly the order #199 cares about.
//
// TIPS
//   dfs(node->right);      just these two lines, in this order
//   dfs(node->left);
//   The node itself is still recorded before both calls, which is what makes it
//   a preorder rather than an inorder or a postorder.

#include "check.h"

// Task: every value of the tree in preorder, except that the right subtree is
// visited before the left one.
//   the tree [3, 9, 20, null, null, 15, 7]  ->  [3, 20, 7, 15, 9]
//   the tree [1, 2, 3, null, 5, null, 4]    ->  [1, 3, 4, 2, 5]
//   an empty tree                           ->  []
vector<int> rightFirstPreorder(TreeNode* root) {
    // TODO: node, then right subtree, then left subtree
    // >>>
    vector<int> res;
    function<void(TreeNode*)> dfs = [&](TreeNode* node) {
        if (node == nullptr) return;
        res.push_back(node->val);
        dfs(node->right);
        dfs(node->left);
    };
    dfs(root);
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    TreeNode* t1 = buildTree({3, 9, 20, nullopt, nullopt, 15, 7});
    TreeNode* t2 = buildTree({1, 2, 3, nullopt, 5, nullopt, 4});
    TreeNode* t3 = buildTree({1, nullopt, 3});
    EXPECT_EQ(rightFirstPreorder(t1), vector<int>({3, 20, 7, 15, 9}));
    EXPECT_EQ(rightFirstPreorder(t2), vector<int>({1, 3, 4, 2, 5}));
    EXPECT_EQ(rightFirstPreorder(t3), vector<int>({1, 3}));
    EXPECT_EQ(rightFirstPreorder(nullptr), vector<int>({}));
    freeTree(t1);
    freeTree(t2);
    freeTree(t3);
    CHECK_REPORT();
}
