// Exercise 543-1  --  height measured in EDGES
//
// Problem 543 counts the length of a path in edges, not in nodes, so the height
// used here is the edge count of the longest downward path:
//
//   empty tree   -> -1
//   single node  ->  0
//   root with one child -> 1
//
// The -1 is not a trick, it is what makes `1 + max(left, right)` come out right
// for a leaf: (-1) and (-1) give 1 + (-1) = 0. If you return 0 for the empty
// tree instead, you are counting nodes, and every later formula shifts by one.
//
// TIPS
//   if (node == nullptr) return -1;
//   int leftH = heightInEdges(node->left);
//   int rightH = heightInEdges(node->right);
//   return 1 + max(leftH, rightH);        std::max of two ints, from <algorithm>
//   Give the locals real names like leftH / rightH. Naming a variable `max` or
//   `count` collides with the std names that `using namespace std;` pulled in,
//   and the resulting error message will not mention your variable at all.

#include "check.h"

// Task: number of edges on the longest path from `root` down to a leaf.
int heightInEdges(TreeNode* root) {
    // TODO: -1 for the empty tree, otherwise one more than the taller child
    // >>>
    if (root == nullptr) return -1;
    int leftH = heightInEdges(root->left);
    int rightH = heightInEdges(root->right);
    return 1 + max(leftH, rightH);
    // <<<
    // STUB: return 0;
}

int main() {
    EXPECT_EQ(heightInEdges(nullptr), -1);

    TreeNode* lonely = buildTree({1});
    EXPECT_EQ(heightInEdges(lonely), 0);

    TreeNode* pair2 = buildTree({1, 2});
    EXPECT_EQ(heightInEdges(pair2), 1);

    TreeNode* wide = buildTree({1, 2, 3, 4, 5});
    EXPECT_EQ(heightInEdges(wide), 2);

    TreeNode* chain = buildTree({1, 2, nullopt, 3, nullopt, 4});
    EXPECT_EQ(heightInEdges(chain), 3);
    EXPECT_EQ(heightInEdges(chain->left), 2);

    freeTree(lonely);
    freeTree(pair2);
    freeTree(wide);
    freeTree(chain);
    CHECK_REPORT();
}
