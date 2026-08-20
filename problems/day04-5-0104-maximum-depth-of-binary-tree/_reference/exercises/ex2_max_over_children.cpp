// Exercise 104-2  --  combining the two children with max, and what an empty tree
//                  must return when the combiner is max
//
// With + the neutral answer was obviously 0. With max it is not obvious: the
// empty tree has to return a number that LOSES every comparison, otherwise it
// poisons the answer of its parent.
//
// TIPS
//   max(a, b)      from <algorithm>, returns the larger of two values.
//                  Both arguments must have the SAME type, or it will not
//                  compile: max(0, x) is fine for two ints, max(0, v.size())
//                  is not, because size() is unsigned.
//   INT_MIN        from <climits>, the smallest int there is. Any real value
//                  beats it, so it is the right neutral answer for max.
//   Name your own variable `best`, not `max`: `using namespace std;` already
//   brings std::max into scope, and a local named max makes the error message
//   for any later mistake unreadable.

#include "check.h"

// Task: the largest value stored anywhere in the tree.
// An empty tree has no values at all, so return INT_MIN.
//   the tree [3, 9, 20, null, null, 15, 7]  ->  20
//   the tree [-10, -3, -20]                 ->  -3
//   an empty tree                           ->  INT_MIN
int maxValue(TreeNode* root) {
    // TODO: same three-line shape as exercise 1, combiner is max
    // >>>
    if (root == nullptr) return INT_MIN;
    int best = root->val;
    best = max(best, maxValue(root->left));
    best = max(best, maxValue(root->right));
    return best;
    // <<<
    // STUB: return 0;
}

int main() {
    TreeNode* t1 = buildTree({3, 9, 20, nullopt, nullopt, 15, 7});
    TreeNode* t2 = buildTree({-10, -3, -20});
    TreeNode* t3 = buildTree({7});
    EXPECT_EQ(maxValue(t1), 20);
    EXPECT_EQ(maxValue(t2), -3);
    EXPECT_EQ(maxValue(t3), 7);
    EXPECT_EQ(maxValue(nullptr), INT_MIN);
    freeTree(t1);
    freeTree(t2);
    freeTree(t3);
    CHECK_REPORT();
}
