// Exercise 101-2  --  the same comparison without recursion, and what a pair is
//
// Exercise 1 recursed on a PAIR of nodes, so the iterative version needs a stack
// whose elements are pairs. `pair<A, B>` is the standard two-field bundle: it
// exists so you do not have to declare a struct every time you want to carry
// two things together. Its members are literally called first and second.
//
//     push the pair (a, b)
//     while the stack is not empty:
//         pop one pair (x, y)
//         both null      -> nothing to check, move on
//         one null       -> the trees differ, answer false
//         values differ  -> answer false
//         otherwise push (x->left, y->left) and (x->right, y->right)
//     nothing ever contradicted -> answer true
//
// TIPS
//   pair<TreeNode*, TreeNode*> p = {a, b};      make one; note the semicolon
//   p.first, p.second                           its two members
//   stack<pair<TreeNode*, TreeNode*>> st;       a stack of them
//   st.push({x, y});                            braces build the pair in place
//   pair<TreeNode*, TreeNode*> top = st.top(); st.pop();   read, then remove
//   auto [x, y] = st.top();                     C++17 shorthand for the same
//                                               read (still needs st.pop())
//   continue;                                   skip to the next loop iteration
//
//   Note the two >> in `stack<pair<TreeNode*, TreeNode*>>`: since C++11 that
//   closes both templates and is not the shift operator.

#include "check.h"

// Task: exactly the answer of exercise 1, computed with a stack instead of
// recursion.
bool sameTreeIterative(TreeNode* a, TreeNode* b) {
    // TODO: push the root pair, then drain the stack
    // >>>
    stack<pair<TreeNode*, TreeNode*>> st;
    st.push({a, b});
    while (!st.empty()) {
        pair<TreeNode*, TreeNode*> top = st.top();
        st.pop();
        TreeNode* x = top.first;
        TreeNode* y = top.second;
        if (x == nullptr && y == nullptr) continue;
        if (x == nullptr || y == nullptr) return false;
        if (x->val != y->val) return false;
        st.push({x->left, y->left});
        st.push({x->right, y->right});
    }
    return true;
    // <<<
    // STUB: return false;
}

int main() {
    TreeNode* a1 = buildTree({1, 2, 3});
    TreeNode* a2 = buildTree({1, 2, 3});
    EXPECT_TRUE(sameTreeIterative(a1, a2));

    TreeNode* b1 = buildTree({1, 2, 3});
    TreeNode* b2 = buildTree({1, 3, 2});
    EXPECT_FALSE(sameTreeIterative(b1, b2));

    TreeNode* c1 = buildTree({1, 2});
    TreeNode* c2 = buildTree({1, nullopt, 2});
    EXPECT_FALSE(sameTreeIterative(c1, c2));

    TreeNode* d1 = buildTree({1, 2, 2, 3, 4, 4, 3});
    TreeNode* d2 = buildTree({1, 2, 2, 3, 4, 4, 3});
    EXPECT_TRUE(sameTreeIterative(d1, d2));

    EXPECT_TRUE(sameTreeIterative(nullptr, nullptr));
    EXPECT_FALSE(sameTreeIterative(a1, nullptr));

    freeTree(a1);
    freeTree(a2);
    freeTree(b1);
    freeTree(b2);
    freeTree(c1);
    freeTree(c2);
    freeTree(d1);
    freeTree(d2);
    CHECK_REPORT();
}
