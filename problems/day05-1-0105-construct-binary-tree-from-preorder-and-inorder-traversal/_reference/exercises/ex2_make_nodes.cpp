// Exercise 105-2  --  creating tree nodes instead of only reading them
//
// Every tree problem so far handed you a tree. From #105 on you build one, so you
// need `new` on a TreeNode and the two pointer assignments that hang a child
// off a parent.
//
// TIPS
//   TreeNode* node = new TreeNode(7);      a fresh node holding 7, both
//                                          children already nullptr
//   node->left = someOtherNode;            hang a subtree on the left
//   node->right = nullptr;                 no right child
//   return nullptr;                        how you return "the empty tree"
//
//   There is no delete anywhere in a LeetCode solution: the judge owns the
//   nodes you return. Do not try to free them.

#include "check.h"

// Task 1: a node holding `val`, with the two given subtrees hanging off it.
// Either subtree may be nullptr.
//   makeNode(1, makeNode(2, nullptr, nullptr), nullptr)  ->  the tree [1, 2]
TreeNode* makeNode(int val, TreeNode* leftChild, TreeNode* rightChild) {
    // TODO: create the node, then attach both children
    // >>>
    TreeNode* node = new TreeNode(val);
    node->left = leftChild;
    node->right = rightChild;
    return node;
    // <<<
    // STUB: return nullptr;
}

// Task 2: a "tree" that is really a chain hanging to the right: v[0] at the
// top, its right child v[1], whose right child is v[2], and so on. Every left
// child is nullptr. An empty vector gives the empty tree.
//   rightChain({1, 2, 3})  ->  the tree [1, null, 2, null, 3]
//   rightChain({})         ->  the empty tree
//
// Two ways to write it, both fine: recursion (the chain of v[1..] hangs off
// v[0]), or a loop that keeps a `tail` pointer at the last node made so far.
TreeNode* rightChain(const vector<int>& v) {
    // TODO: build the chain
    // >>>
    if (v.empty()) return nullptr;
    TreeNode* root = new TreeNode(v[0]);
    TreeNode* tail = root;
    for (int i = 1; i < (int)v.size(); ++i) {
        tail->right = new TreeNode(v[i]);
        tail = tail->right;
    }
    return root;
    // <<<
    // STUB: return nullptr;
}

int main() {
    TreeNode* a = makeNode(1, makeNode(2, nullptr, nullptr), nullptr);
    EXPECT_EQ(treeToVector(a), vector<optional<int>>({1, 2}));
    TreeNode* b = makeNode(3, makeNode(9, nullptr, nullptr),
                           makeNode(20, nullptr, nullptr));
    EXPECT_EQ(treeToVector(b), vector<optional<int>>({3, 9, 20}));
    TreeNode* c = rightChain(vector<int>({1, 2, 3}));
    EXPECT_EQ(treeToVector(c),
              vector<optional<int>>({1, nullopt, 2, nullopt, 3}));
    TreeNode* d = rightChain(vector<int>({8}));
    EXPECT_EQ(treeToVector(d), vector<optional<int>>({8}));
    TreeNode* e = rightChain(vector<int>({}));
    EXPECT_EQ(treeToVector(e), vector<optional<int>>({}));
    freeTree(a);
    freeTree(b);
    freeTree(c);
    freeTree(d);
    CHECK_REPORT();
}
