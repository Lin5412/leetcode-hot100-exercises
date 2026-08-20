// Exercise 437-1  --  count the downward paths that START at a given node
//
// Fix the starting node. A path may stop at that node, or go one step down, or
// two, ... and it must always keep going downwards. Instead of carrying the sum
// collected so far, carry what is still MISSING:
//
//   countFrom(node, remaining):
//       node == nullptr -> 0 paths
//       rest = remaining - node->val
//       this node finishes a path exactly when rest == 0
//       plus countFrom(node->left, rest) plus countFrom(node->right, rest)
//
// Both children are explored and the counts are ADDED, because a path down the
// left and a path down the right are two different paths.
//
// TIPS
//   long long rest = remaining - node->val;
//   int total = (rest == 0) ? 1 : 0;      // or an if
//   total += countFrom(node->left, rest);
//   Why long long: node values reach 1e9 and a path may hold a thousand of them,
//   so an int would overflow silently. The parameter is already long long; keep
//   every intermediate that touches it long long too. The COUNT stays int.
//   Do not stop when rest becomes 0: values can be negative, so a longer path
//   may hit the target again further down.

#include "check.h"

// Task: how many downward paths starting exactly at `node` add up to `remaining`?
//   Tree [10, 5, -3] with remaining 15 -> 1  (the path 10 -> 5)
int countFrom(TreeNode* node, long long remaining) {
    // TODO: subtract this node, count a hit, add both children
    // >>>
    if (node == nullptr) return 0;
    long long rest = remaining - node->val;
    int total = (rest == 0) ? 1 : 0;
    total += countFrom(node->left, rest);
    total += countFrom(node->right, rest);
    return total;
    // <<<
    // STUB: return 0;
}

int main() {
    TreeNode* tree = buildTree({10, 5, -3});
    EXPECT_EQ(countFrom(tree, 15), 1);
    EXPECT_EQ(countFrom(tree, 10), 1);
    EXPECT_EQ(countFrom(tree, 7), 1);
    EXPECT_EQ(countFrom(tree, 99), 0);

    // Zero-valued nodes make several different paths reach the same sum.
    TreeNode* zeros = buildTree({1, 0, 0});
    EXPECT_EQ(countFrom(zeros, 1), 3);

    // A longer path can hit the target again after passing it.
    TreeNode* chain = buildTree({2, nullopt, 0, nullopt, -2, nullopt, 2});
    EXPECT_EQ(countFrom(chain, 2), 3);

    EXPECT_EQ(countFrom(nullptr, 0), 0);

    // Large values: an int intermediate wraps around here, long long does not.
    TreeNode* huge = buildTree({1000000000, nullopt, 1000000000, nullopt, 1000000000});
    EXPECT_EQ(countFrom(huge, 3000000000LL), 1);

    freeTree(tree);
    freeTree(zeros);
    freeTree(chain);
    freeTree(huge);
    CHECK_REPORT();
}
