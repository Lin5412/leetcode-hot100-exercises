// Exercise 543-2  --  return one thing, record another, in a single walk
//
// Exercise 437-2 answered "run a recursion at every node" by nesting two walks,
// which costs O(n * h). When the per-node quantity can be computed from the two
// children's heights, one walk is enough:
//
//   height(node):
//       node == nullptr -> return -1
//       leftH = height(node->left)
//       rightH = height(node->right)
//       best = max(best, <the quantity this node contributes>)   <-- record
//       return 1 + max(leftH, rightH)                            <-- return
//
// Two different values, and mixing them up is the standard bug: what the caller
// needs (the height) is not what the answer is (the best over all nodes). `best`
// lives outside the recursion and is captured by reference.
//
// The quantity here is the AVL balance factor of the node: abs of the difference
// between the two children's heights. The answer is its largest value anywhere
// in the tree (0 means the tree is perfectly balanced everywhere).
//
// TIPS
//   int best = 0;
//   function<int(TreeNode*)> height = [&](TreeNode* node) -> int { ... };
//   height(root);
//   return best;
//   The `-> int` after the parameter list states the lambda's return type; with
//   a recursive lambda it is not optional, the compiler cannot deduce a type it
//   is still in the middle of defining.
//   best = max(best, abs(leftH - rightH));      abs is from <cstdlib>

#include "check.h"

// Task: the largest abs(height(left) - height(right)) over all nodes, with the
// height of exercise 1 (empty = -1).
//   Tree [1, 2, 3, 4, 5]: node 1 has children of height 1 and 0 -> 1
//                         node 2 has children of height 0 and 0 -> 0
//   so the answer is 1.
int maxBalanceFactor(TreeNode* root) {
    // TODO: one height walk that also keeps the largest difference seen
    // >>>
    int best = 0;
    function<int(TreeNode*)> height = [&](TreeNode* node) -> int {
        if (node == nullptr) return -1;
        int leftH = height(node->left);
        int rightH = height(node->right);
        best = max(best, abs(leftH - rightH));
        return 1 + max(leftH, rightH);
    };
    height(root);
    return best;
    // <<<
    // STUB: return -1;
}

int main() {
    TreeNode* lonely = buildTree({1});
    EXPECT_EQ(maxBalanceFactor(lonely), 0);

    TreeNode* balanced = buildTree({1, 2, 3});
    EXPECT_EQ(maxBalanceFactor(balanced), 0);

    TreeNode* wide = buildTree({1, 2, 3, 4, 5});
    EXPECT_EQ(maxBalanceFactor(wide), 1);

    TreeNode* chain = buildTree({1, 2, nullopt, 3, nullopt, 4});
    EXPECT_EQ(maxBalanceFactor(chain), 3);

    // The worst node is not the root here: the root sits at 1, while node 2 has
    // a height-1 left child and no right child at all.
    TreeNode* skewed = buildTree({1, 2, 3, 4, nullopt, 6, nullopt, 5});
    EXPECT_EQ(maxBalanceFactor(skewed), 2);

    EXPECT_EQ(maxBalanceFactor(nullptr), 0);

    freeTree(lonely);
    freeTree(balanced);
    freeTree(wide);
    freeTree(chain);
    freeTree(skewed);
    CHECK_REPORT();
}
