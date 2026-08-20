// Exercise 230-2  --  count visited nodes and stop as soon as the k-th shows up
//
// A traversal that has to stop early needs two pieces of shared state:
//   seen      how many nodes have been visited so far
//   ansValue  the value picked up when seen reached k
// Both live OUTSIDE the recursion and are captured by reference, exactly like
// `res` in exercise 1.
//
//   dfs(node):
//       if node == nullptr or seen >= k: return      <-- second half = early exit
//       ++seen
//       if seen == k: ansValue = node->val; return
//       dfs(node->left)
//       dfs(node->right)
//
// Once `seen` reaches k every further call returns at the first line, so the
// rest of the tree is never touched. That guard is the whole trick; a `return`
// deep inside a recursion only ends ONE call, it cannot end the whole walk.
//
// This exercise uses PRE-order (record the node before its children) so that the
// counting machinery is the only new thing. Problem 230 is this file with the
// recording moved to the in-order position.
//
// TIPS
//   int seen = 0;
//   int ansValue = 0;
//   function<void(TreeNode*)> dfs = [&](TreeNode* node) { ... };
//   dfs(root);
//   return ansValue;
//   `[&]` captures seen / ansValue / k by reference, so all levels share them.

#include "check.h"

// Task: return the value of the k-th node in pre-order (k is 1-indexed and never
// larger than the number of nodes).
//   Tree [1, 2, 3, 4, 5] visits 1, 2, 4, 5, 3 in pre-order,
//   so kthPreorder(root, 3) -> 4.
int kthPreorder(TreeNode* root, int k) {
    // TODO: walk pre-order, counting, and stop the moment the k-th is reached
    // >>>
    int seen = 0;
    int ansValue = 0;
    function<void(TreeNode*)> dfs = [&](TreeNode* node) {
        if (node == nullptr || seen >= k) return;
        ++seen;
        if (seen == k) {
            ansValue = node->val;
            return;
        }
        dfs(node->left);
        dfs(node->right);
    };
    dfs(root);
    return ansValue;
    // <<<
    // STUB: return -1;
}

int main() {
    TreeNode* tree = buildTree({1, 2, 3, 4, 5});
    EXPECT_EQ(kthPreorder(tree, 1), 1);
    EXPECT_EQ(kthPreorder(tree, 2), 2);
    EXPECT_EQ(kthPreorder(tree, 3), 4);
    EXPECT_EQ(kthPreorder(tree, 4), 5);
    EXPECT_EQ(kthPreorder(tree, 5), 3);

    TreeNode* chain = buildTree({9, nullopt, 8, nullopt, 7});
    EXPECT_EQ(kthPreorder(chain, 1), 9);
    EXPECT_EQ(kthPreorder(chain, 3), 7);

    freeTree(tree);
    freeTree(chain);
    CHECK_REPORT();
}
