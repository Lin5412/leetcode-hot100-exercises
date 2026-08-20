// Exercise 124-3  --  one recursion, two quantities
//
// Sometimes the value a recursion must RETURN is not the value you are looking
// for. The standard move is to keep a second variable outside the recursion and
// update it at every node:
//
//     int best = INT_MIN;
//     function<int(TreeNode*)> visit = [&](TreeNode* node) -> int {
//         if (node == nullptr) return 0;
//         int total = node->val + visit(node->left) + visit(node->right);
//         best = max(best, total);      // record, but do not return, this
//         return total;                 // what the parent needs
//     };
//     visit(root);
//     return best;
//
// Here both quantities happen to be the same number, which makes the pattern
// easy to see. In the real problem they differ -- that is exercise 1's point (1)
// versus point (2) -- but the shape of the code is exactly this one.
//
// Why INT_MIN and not 0: values may be negative, and the answer is then
// negative too. Starting a maximum at 0 silently makes 0 the floor of the
// answer, which is wrong here and wrong in the real problem.
//
// TIPS
//   INT_MIN, INT_MAX                    int extremes, from <climits>
//   best = max(best, total);            the running-maximum idiom
//   function<int(TreeNode*)> visit = [&](TreeNode* node) -> int { ... };
//     the `-> int` is worth writing when a lambda has several return statements
//     of the same type; without it the compiler deduces from the first one.
//   Alternatively use a helper  int visit(TreeNode* node, int& best)  and pass
//   best by reference all the way down. Same thing, no lambda.

#include "check.h"

// Task: over every node of the tree, the largest sum of the whole subtree
// rooted at that node. Return 0 for an empty tree.
//   the tree {1, 2, 3}      -> 6    (the whole tree)
//   the tree {-5, -2, -3}   -> -2   (just the node -2 on its own)
int maxSubtreeSum(TreeNode* root) {
    // TODO: return the subtree sum, record the best one seen
    // >>>
    if (root == nullptr) return 0;
    int best = INT_MIN;
    function<int(TreeNode*)> visit = [&](TreeNode* node) -> int {
        if (node == nullptr) return 0;
        int total = node->val + visit(node->left) + visit(node->right);
        best = max(best, total);
        return total;
    };
    visit(root);
    return best;
    // <<<
    // STUB: return 0;
}

int main() {
    TreeNode* t1 = buildTree({1, 2, 3});
    EXPECT_EQ(maxSubtreeSum(t1), 6);

    TreeNode* t2 = buildTree({-10, 9, 20, nullopt, nullopt, 15, 7});
    EXPECT_EQ(maxSubtreeSum(t2), 42);

    TreeNode* t3 = buildTree({-5, -2, -3});
    EXPECT_EQ(maxSubtreeSum(t3), -2);

    TreeNode* t4 = buildTree({5});
    EXPECT_EQ(maxSubtreeSum(t4), 5);

    TreeNode* t5 = buildTree({1, -2, 3, 4});
    EXPECT_EQ(maxSubtreeSum(t5), 6);

    EXPECT_EQ(maxSubtreeSum(nullptr), 0);

    freeTree(t1);
    freeTree(t2);
    freeTree(t3);
    freeTree(t4);
    freeTree(t5);
    CHECK_REPORT();
}
