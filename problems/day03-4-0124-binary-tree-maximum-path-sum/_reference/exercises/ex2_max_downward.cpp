// Exercise 124-2  --  the best strictly downward path from a node
//
// This is quantity (1) of exercise 1, computed for real over a tree:
//
//     maxDownward(node) = node->val + bestBranch(maxDownward(node->left),
//                                                maxDownward(node->right))
//
// The path must start at node and may stop anywhere below it, so its value is
// never smaller than node->val alone -- even when node->val is negative, the
// path has to contain it.
//
// For a null child return 0. Read that 0 as "this side contributes nothing",
// not as "there is a path worth 0": bestBranch clamps at 0 anyway, so the two
// readings never disagree.
//
// TIPS
//   if (root == nullptr) return 0;
//   int leftGain = maxDownward(root->left);      recurse once per child, and
//   int rightGain = maxDownward(root->right);    store the results in variables
//   return root->val + max(0, max(leftGain, rightGain));
//   Two recursive calls, not four: calling maxDownward again inside the max
//   would recompute whole subtrees and blow up the running time.

#include "check.h"

// Task: the largest sum over all paths that start at root and only ever go
// down. A null tree is 0.
//   the tree {1, 2, 3}                                   -> 4   (1 + 3)
//   the tree {-10, 9, 20, nullopt, nullopt, 15, 7}       -> 25  (-10 + 20 + 15)
//   the tree {-3}                                        -> -3
int maxDownward(TreeNode* root) {
    // TODO: recurse into both children, keep the better non-negative one
    // >>>
    if (root == nullptr) return 0;
    int leftGain = maxDownward(root->left);
    int rightGain = maxDownward(root->right);
    return root->val + max(0, max(leftGain, rightGain));
    // <<<
    // STUB: return 0;
}

int main() {
    TreeNode* t1 = buildTree({1, 2, 3});
    EXPECT_EQ(maxDownward(t1), 4);

    TreeNode* t2 = buildTree({-10, 9, 20, nullopt, nullopt, 15, 7});
    EXPECT_EQ(maxDownward(t2), 25);
    EXPECT_EQ(maxDownward(t2->right), 35);

    TreeNode* t3 = buildTree({-3});
    EXPECT_EQ(maxDownward(t3), -3);

    TreeNode* t4 = buildTree({2, -1});
    EXPECT_EQ(maxDownward(t4), 2);

    TreeNode* t5 = buildTree({5, 4, 8, 11, nullopt, 13, 4,
                              7, 2, nullopt, nullopt, nullopt, 1});
    EXPECT_EQ(maxDownward(t5), 27);

    EXPECT_EQ(maxDownward(nullptr), 0);

    freeTree(t1);
    freeTree(t2);
    freeTree(t3);
    freeTree(t4);
    freeTree(t5);
    CHECK_REPORT();
}
