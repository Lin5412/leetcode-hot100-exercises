// Exercise 199-1  --  carry the depth down the recursion, and grow the result on
//                  demand
//
// Problem 102 got the levels of a tree with a queue. A plain DFS can do the
// same, if every recursive call is told how deep it is. The trick that turns
// "I am at depth d" into "this is a level I have never reached before" is one
// comparison:
//
//     if (depth == (int)res.size()) res.push_back(<the fresh entry>);
//
// It works because a DFS reaches depth d for the first time only after every
// depth above it already has its entry, so res.size() is always exactly the
// first depth not yet recorded.
//
// TIPS
//   function<void(TreeNode*, int)> dfs = [&](TreeNode* node, int depth) {
//       if (node == nullptr) return;
//       ...
//       dfs(node->left, depth + 1);
//       dfs(node->right, depth + 1);
//   };
//   dfs(root, 0);                  the root sits at depth 0
//
//   res.push_back(0);              append a fresh counter for a new depth
//   res[depth] += 1;               bump the counter of this depth
//   (int)res.size()                cast before comparing against an int, or
//                                  -Wall warns about signed vs unsigned

#include "check.h"

// Task: how many nodes sit at each depth, depth 0 first.
//   the tree [3, 9, 20, null, null, 15, 7]      ->  [1, 2, 2]
//   the tree [1, 2, 3, 4, null, null, null, 5]  ->  [1, 2, 1, 1]
//   an empty tree                               ->  []
vector<int> nodesPerDepth(TreeNode* root) {
    // TODO: one DFS carrying depth, growing res whenever a new depth shows up
    // >>>
    vector<int> res;
    function<void(TreeNode*, int)> dfs = [&](TreeNode* node, int depth) {
        if (node == nullptr) return;
        if (depth == (int)res.size()) res.push_back(0);
        res[depth] += 1;
        dfs(node->left, depth + 1);
        dfs(node->right, depth + 1);
    };
    dfs(root, 0);
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    TreeNode* t1 = buildTree({3, 9, 20, nullopt, nullopt, 15, 7});
    TreeNode* t2 = buildTree({1, 2, 3, 4, nullopt, nullopt, nullopt, 5});
    TreeNode* t3 = buildTree({1});
    EXPECT_EQ(nodesPerDepth(t1), vector<int>({1, 2, 2}));
    EXPECT_EQ(nodesPerDepth(t2), vector<int>({1, 2, 1, 1}));
    EXPECT_EQ(nodesPerDepth(t3), vector<int>({1}));
    EXPECT_EQ(nodesPerDepth(nullptr), vector<int>({}));
    freeTree(t1);
    freeTree(t2);
    freeTree(t3);
    CHECK_REPORT();
}
