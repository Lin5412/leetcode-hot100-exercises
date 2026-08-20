// Exercise 208-3  --  inserting a word: the same walk, but building as it goes
//
// Insertion is exercise 2's walk with one change: a missing edge is not a dead
// end any more, it is a node you create and then step into.
//
//   node = root
//   for each char c in s:
//       if node->kids[c - 'a'] == nullptr:
//           node->kids[c - 'a'] = new TrieNode();
//       node = node->kids[c - 'a'];
//   node->isEnd = true;          <-- after the loop, exactly once
//
// Inserting "cat" and then "car" allocates 3 + 1 nodes, not 3 + 3: the second
// insertion finds the "c" and "ca" edges already there and only builds the last
// one. Re-inserting a word that is already stored allocates nothing at all and
// simply re-sets a flag that was already true.
//
// Setting isEnd inside the loop instead of after it would mark every prefix as
// a stored word, and then search("app") would wrongly return true after only
// "apple" was inserted.
//
// TIPS
//   node->kids[k] = new TrieNode();     allocate one node and hang it on edge k
//   node = node->kids[k];               step into it -- one statement, easy to
//                                       forget, and forgetting it builds a
//                                       26-way star instead of a chain
//   node->isEnd = true;                 after the loop
//   `walk` below is exercise 2's answer, given to you so the checks can look
//   inside the tree you built.

#include "check.h"

struct TrieNode {
    TrieNode* kids[26] = {};
    bool isEnd = false;
};

static TrieNode* walk(TrieNode* root, const string& s) {
    TrieNode* node = root;
    for (char c : s) {
        int k = c - 'a';
        if (node->kids[k] == nullptr) return nullptr;
        node = node->kids[k];
    }
    return node;
}

static int childCount(TrieNode* node) {
    int total = 0;
    for (int i = 0; i < 26; ++i) {
        if (node->kids[i] != nullptr) ++total;
    }
    return total;
}

// Task: store w in the trie rooted at `root`, creating only the nodes that are
// missing, and mark the last node as the end of a word. w is never empty here.
void addWord(TrieNode* root, const string& w) {
    // TODO: walk down, creating a node whenever the edge is missing
    // >>>
    TrieNode* node = root;
    for (char c : w) {
        int k = c - 'a';
        if (node->kids[k] == nullptr) node->kids[k] = new TrieNode();
        node = node->kids[k];
    }
    node->isEnd = true;
    // <<<
    // STUB: (void)w;
}

int main() {
    TrieNode* root = new TrieNode();
    addWord(root, "cat");

    TrieNode* cat = walk(root, "cat");
    EXPECT_TRUE(cat != nullptr && cat->isEnd);

    TrieNode* ca = walk(root, "ca");
    EXPECT_TRUE(ca != nullptr && !ca->isEnd);

    addWord(root, "car");
    TrieNode* car = walk(root, "car");
    EXPECT_TRUE(car != nullptr && car->isEnd);

    // "cat" and "car" share the c -> a chain, so the root still has one edge
    // and the "ca" node has two.
    EXPECT_EQ(childCount(root), 1);
    TrieNode* ca2 = walk(root, "ca");
    EXPECT_EQ(ca2 == nullptr ? -1 : childCount(ca2), 2);

    addWord(root, "do");
    EXPECT_EQ(childCount(root), 2);
    EXPECT_TRUE(walk(root, "dog") == nullptr);

    // Re-inserting a stored word changes nothing.
    addWord(root, "cat");
    EXPECT_EQ(childCount(root), 2);
    CHECK_REPORT();
}
