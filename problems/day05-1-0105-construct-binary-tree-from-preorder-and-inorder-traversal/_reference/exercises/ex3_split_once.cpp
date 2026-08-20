// Exercise 105-3  --  one step of the split, and nothing else
//
// preorder is  root, (whole left subtree), (whole right subtree)
// inorder is   (whole left subtree), root, (whole right subtree)
//
// So, for a non-empty tree:
//   preorder[0] is the root value.
//   Find that value in inorder, say at position k. Everything before position k
//   is the left subtree, everything after it is the right subtree.
//   The left subtree therefore has exactly k nodes, which is what tells you
//   where to cut preorder: the k entries right after preorder[0].
//
//     preorder = [3, | 9, | 20, 15, 7]        k = 1
//     inorder  = [9, | 3, | 15, 20, 7]
//
// This exercise does that cut ONCE and stops. No recursion, no nodes.
//
// TIPS
//   vector<int> part(v.begin() + from, v.begin() + to);   half open, from exercise 1
//   v.end()                                               one past the last element
//   return {a, b, c, d};        a vector<vector<int>> built from four vectors
//   The four pieces you want, if k is the position of the root in inorder:
//       preLeft   preorder[1 .. 1 + k)
//       inLeft    inorder [0 .. k)
//       preRight  preorder[1 + k .. end)
//       inRight   inorder [k + 1 .. end)

#include "check.h"

// Task: given the preorder and inorder of ONE non-empty tree, return the four
// pieces {preLeft, inLeft, preRight, inRight} describing its two subtrees.
//   preorder [3, 9, 20, 15, 7], inorder [9, 3, 15, 20, 7]
//     -> [[9], [9], [20, 15, 7], [15, 20, 7]]
//   preorder [-1], inorder [-1]
//     -> [[], [], [], []]
vector<vector<int>> splitOnce(const vector<int>& preorder,
                              const vector<int>& inorder) {
    // TODO: locate the root inside inorder, then cut both vectors
    // >>>
    int rootVal = preorder[0];
    int k = 0;
    while (inorder[k] != rootVal) ++k;
    vector<int> preLeft(preorder.begin() + 1, preorder.begin() + 1 + k);
    vector<int> inLeft(inorder.begin(), inorder.begin() + k);
    vector<int> preRight(preorder.begin() + 1 + k, preorder.end());
    vector<int> inRight(inorder.begin() + k + 1, inorder.end());
    return {preLeft, inLeft, preRight, inRight};
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(splitOnce(vector<int>({3, 9, 20, 15, 7}),
                        vector<int>({9, 3, 15, 20, 7})),
              vector<vector<int>>({{9}, {9}, {20, 15, 7}, {15, 20, 7}}));
    EXPECT_EQ(splitOnce(vector<int>({-1}), vector<int>({-1})),
              vector<vector<int>>({{}, {}, {}, {}}));
    EXPECT_EQ(splitOnce(vector<int>({1, 2, 3}), vector<int>({3, 2, 1})),
              vector<vector<int>>({{2, 3}, {3, 2}, {}, {}}));
    EXPECT_EQ(splitOnce(vector<int>({1, 2, 3}), vector<int>({1, 2, 3})),
              vector<vector<int>>({{}, {}, {2, 3}, {2, 3}}));
    CHECK_REPORT();
}
