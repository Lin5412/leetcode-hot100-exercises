// Exercise 208-1  --  what a trie node actually is
//
// A trie is a tree, but its edges are labelled instead of its nodes. Nothing
// stores a letter: the letter is which POINTER you followed to get there. So a
// node needs exactly two things:
//
//   struct TrieNode {
//       TrieNode* kids[26] = {};   // kids[0] is the 'a' edge ... kids[25] the 'z' edge
//       bool isEnd = false;        // does a word END here?
//   };
//
// `= {}` value-initialises the array, i.e. all 26 pointers start as nullptr.
// A null slot means "no such edge", which is also how a leaf is represented --
// there is no separate leaf type.
//
// The word stored at a node is the path from the root to it, so the root itself
// stands for the empty string. Storing "cat" and "car" costs 4 nodes, not 6,
// because the "ca" part is shared. That sharing is the whole point: it is why
// answering "does any stored word start with this prefix?" is one walk down.
//
// `isEnd` is the other half. After inserting "apple", the node reached by "app"
// exists but has isEnd == false: "app" is a prefix of a stored word, but is not
// itself a stored word. That single flag is the entire difference between
// search() and startsWith().
//
// TIPS
//   node->kids[i]         follow a pointer to a member (node is a TrieNode*)
//   c - 'a'               turn a lowercase letter into 0..25. 'a'-'a' == 0,
//                         'z'-'a' == 25. Same trick as digits[i] - '2' on day 1.
//   node->kids[c - 'a'] != nullptr        is there an edge labelled c?
//   for (int i = 0; i < 26; ++i)          visit every possible edge

#include "check.h"

struct TrieNode {
    TrieNode* kids[26] = {};
    bool isEnd = false;
};

// Task 1: does `node` have an edge labelled c? c is always lowercase a-z.
//   a node with only an 'a' edge:  hasChild(node, 'a') -> true
//                                  hasChild(node, 'b') -> false
bool hasChild(TrieNode* node, char c) {
    // TODO: one line
    // >>>
    return node->kids[c - 'a'] != nullptr;
    // <<<
    // STUB: return false;
}

// Task 2: how many edges does `node` have?
//   a fresh node -> 0
int childCount(TrieNode* node) {
    // TODO: check all 26 slots and count the non-null ones
    // >>>
    int total = 0;
    for (int i = 0; i < 26; ++i) {
        if (node->kids[i] != nullptr) ++total;
    }
    return total;
    // <<<
    // STUB: return -1;
}

int main() {
    TrieNode* root = new TrieNode();
    root->kids['a' - 'a'] = new TrieNode();
    root->kids['z' - 'a'] = new TrieNode();

    EXPECT_TRUE(hasChild(root, 'a'));
    EXPECT_TRUE(hasChild(root, 'z'));
    EXPECT_FALSE(hasChild(root, 'b'));
    EXPECT_EQ(childCount(root), 2);

    TrieNode* leaf = new TrieNode();
    EXPECT_EQ(childCount(leaf), 0);
    EXPECT_FALSE(hasChild(leaf, 'a'));
    EXPECT_FALSE(leaf->isEnd);
    CHECK_REPORT();
}
