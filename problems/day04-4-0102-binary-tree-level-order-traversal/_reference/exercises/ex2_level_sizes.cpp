// Exercise 102-2  --  cut the BFS walk into levels
//
// Exercise 1 gave you one flat stream of nodes. To know where each level ends,
// use this fact: at the moment the while loop starts a new round, the queue
// holds EXACTLY the nodes of one level and nothing else. So snapshot its size
// first, then take out exactly that many nodes.
//
// TIPS
//   int levelSize = (int)q.size();      snapshot BEFORE touching the queue
//   for (int i = 0; i < levelSize; ++i) {
//       TreeNode* cur = q.front();
//       q.pop();
//       ... push cur's non-null children ...
//   }
//   The cast to int is there because size() is size_t (unsigned); comparing an
//   unsigned against an int i would compile but warn under -Wall.
//
// Skeleton
//   while the queue is not empty:            <-- one round = one level
//       levelSize = q.size()
//       for i in 0 .. levelSize-1:           <-- one iteration = one node
//           take one out, push its children
//       record whatever this level should contribute

#include "check.h"

// Task: return how many nodes sit on each level, top level first.
//   the tree [3, 9, 20, null, null, 15, 7]        ->  [1, 2, 2]
//   the tree [1, 2, 3, 4, null, null, null, 5]    ->  [1, 2, 1, 1]
//   an empty tree                                 ->  []
vector<int> levelSizes(TreeNode* root) {
    // TODO: run the skeleton above
    // >>>
    vector<int> res;
    if (root == nullptr) return res;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        int levelSize = (int)q.size();
        res.push_back(levelSize);
        for (int i = 0; i < levelSize; ++i) {
            TreeNode* cur = q.front();
            q.pop();
            if (cur->left != nullptr) q.push(cur->left);
            if (cur->right != nullptr) q.push(cur->right);
        }
    }
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    TreeNode* t1 = buildTree({3, 9, 20, nullopt, nullopt, 15, 7});
    TreeNode* t2 = buildTree({1, 2, 3, 4, nullopt, nullopt, nullopt, 5});
    TreeNode* t3 = buildTree({1});
    EXPECT_EQ(levelSizes(t1), vector<int>({1, 2, 2}));
    EXPECT_EQ(levelSizes(t2), vector<int>({1, 2, 1, 1}));
    EXPECT_EQ(levelSizes(t3), vector<int>({1}));
    EXPECT_EQ(levelSizes(nullptr), vector<int>({}));
    freeTree(t1);
    freeTree(t2);
    freeTree(t3);
    CHECK_REPORT();
}
