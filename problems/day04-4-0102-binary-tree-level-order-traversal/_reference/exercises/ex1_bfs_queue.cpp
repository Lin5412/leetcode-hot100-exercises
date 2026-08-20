// Exercise 102-1  --  walk a tree with std::queue
//
// Depth first (recursion) is what you used on day 3. Breadth first needs an
// explicit queue: take a node out of the front, put its children at the back.
//
// TIPS -- the whole queue API you need
//   queue<TreeNode*> q;        a queue of node pointers
//   q.push(root);              append one element at the BACK
//   q.front()                  read the FRONT element, does not remove it
//   q.pop();                   remove the front element, returns nothing
//   q.empty()                  true when the queue holds nothing
//   q.size()                   how many elements it holds right now
//
//   Taking one out is always these two lines together:
//       TreeNode* cur = q.front();
//       q.pop();
//
//   Never push a null child, or the loop will dereference a null pointer:
//       if (cur->left != nullptr) q.push(cur->left);
//
// Skeleton
//   if root is null, return an empty vector
//   push root
//   while the queue is not empty:
//       take the front node out
//       record cur->val
//       push its non-null children, left first then right

#include "check.h"

// Task: return every value of the tree in breadth-first order (level by level,
// left to right), as ONE flat vector.
//   the tree [3, 9, 20, null, null, 15, 7]  ->  [3, 9, 20, 15, 7]
//   an empty tree                           ->  []
vector<int> bfsOrder(TreeNode* root) {
    // TODO: run the skeleton above
    // >>>
    vector<int> res;
    if (root == nullptr) return res;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* cur = q.front();
        q.pop();
        res.push_back(cur->val);
        if (cur->left != nullptr) q.push(cur->left);
        if (cur->right != nullptr) q.push(cur->right);
    }
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    TreeNode* t1 = buildTree({3, 9, 20, nullopt, nullopt, 15, 7});
    TreeNode* t2 = buildTree({1});
    TreeNode* t3 = buildTree({1, 2, 3, 4, nullopt, nullopt, nullopt, 5});
    EXPECT_EQ(bfsOrder(t1), vector<int>({3, 9, 20, 15, 7}));
    EXPECT_EQ(bfsOrder(t2), vector<int>({1}));
    EXPECT_EQ(bfsOrder(t3), vector<int>({1, 2, 3, 4, 5}));
    EXPECT_EQ(bfsOrder(nullptr), vector<int>({}));
    freeTree(t1);
    freeTree(t2);
    freeTree(t3);
    CHECK_REPORT();
}
