// Exercise 94-3  --  the same walk without recursion, using an explicit stack
//
// Recursion is a stack the compiler manages for you. Doing it by hand is the
// follow-up this problem asks for, and `stack` is one more container you have
// not written yet, so here it is on the easiest of the three orders: preorder.
//
//     push the root
//     while the stack is not empty:
//         pop one node, record its value
//         push its RIGHT child, then its LEFT child   (if they exist)
//
// Right before left, because a stack hands back the last thing pushed, and
// preorder wants the left subtree first.
//
// TIPS
//   stack<TreeNode*> st;            an empty stack of node pointers
//   st.push(root);                  put one on top
//   st.empty()                      true when nothing is left
//   st.top()                        look at the top element (does NOT remove it)
//   st.pop();                       remove the top element (returns nothing!)
//   TreeNode* node = st.top(); st.pop();     the standard read-and-remove pair
//
//   `top()` returning the element and `pop()` returning void is a C++ quirk you
//   just have to remember: you always need both lines.
//   Do not push a null child; guard with  if (node->right != nullptr).

#include "check.h"

// Task: the same preorder as exercise 2, but with a stack instead of recursion.
//   the tree {1, 2, 3}          -> [1, 2, 3]
//   the tree {1, nullopt, 2, 3} -> [1, 2, 3]
//   nullptr                     -> []
vector<int> preorderIterative(TreeNode* root) {
    // TODO: push, pop, record, push the two children in the right order
    // >>>
    vector<int> res;
    if (root == nullptr) return res;
    stack<TreeNode*> st;
    st.push(root);
    while (!st.empty()) {
        TreeNode* node = st.top();
        st.pop();
        res.push_back(node->val);
        if (node->right != nullptr) st.push(node->right);
        if (node->left != nullptr) st.push(node->left);
    }
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    TreeNode* t1 = buildTree({1, 2, 3});
    EXPECT_EQ(preorderIterative(t1), vector<int>({1, 2, 3}));

    TreeNode* t2 = buildTree({1, nullopt, 2, 3});
    EXPECT_EQ(preorderIterative(t2), vector<int>({1, 2, 3}));

    TreeNode* t3 = buildTree({1, 2, 3, 4, 5, nullopt, 8, nullopt, nullopt, 6, 7, 9});
    EXPECT_EQ(preorderIterative(t3), vector<int>({1, 2, 4, 5, 6, 7, 3, 8, 9}));

    TreeNode* t4 = buildTree({5, 4, nullopt, 3, nullopt, 2});
    EXPECT_EQ(preorderIterative(t4), vector<int>({5, 4, 3, 2}));

    EXPECT_EQ(preorderIterative(nullptr), vector<int>({}));

    freeTree(t1);
    freeTree(t2);
    freeTree(t3);
    freeTree(t4);
    CHECK_REPORT();
}
