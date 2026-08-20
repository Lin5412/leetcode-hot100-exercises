// Exercise 208-2  --  walking a string down the tree
//
// Every query on a trie is the same walk: start at the root, and for each
// character of the string follow the edge with that label. If the edge is
// missing, the string is not spelled anywhere in the tree and you stop right
// there.
//
//   node = root
//   for each char c in s:
//       if node->kids[c - 'a'] == nullptr:  return nullptr
//       node = node->kids[c - 'a']
//   return node
//
// The walk costs O(length of s) and does not depend on how many words the trie
// holds -- that is the property the whole data structure exists for.
//
// The empty string walks zero edges and lands on the root, which is correct:
// the root is the node for "".
//
// TIPS
//   TrieNode* node = root;         a pointer variable you re-point as you go
//   for (char c : s) { ... }       range-for over a string, c is each char
//   int k = c - 'a';               the slot index, computed once per step
//   if (node->kids[k] == nullptr) return nullptr;
//   node = node->kids[k];
//   Returning nullptr is a normal answer here, not an error. Every caller must
//   test it before dereferencing.

#include "check.h"

struct TrieNode {
    TrieNode* kids[26] = {};
    bool isEnd = false;
};

// The trie below, wired up by hand one node at a time. It holds "cat", "car"
// and "do". Note that "ca" and "c" are nodes too, with isEnd == false.
//
//   root --c--> * --a--> * --t--> * (end)
//                          --r--> * (end)
//        --d--> * --o--> * (end)
static TrieNode* buildSample() {
    TrieNode* root = new TrieNode();
    TrieNode* cNode = new TrieNode();
    TrieNode* caNode = new TrieNode();
    TrieNode* catNode = new TrieNode();
    TrieNode* carNode = new TrieNode();
    TrieNode* dNode = new TrieNode();
    TrieNode* doNode = new TrieNode();
    root->kids['c' - 'a'] = cNode;
    cNode->kids['a' - 'a'] = caNode;
    caNode->kids['t' - 'a'] = catNode;
    caNode->kids['r' - 'a'] = carNode;
    root->kids['d' - 'a'] = dNode;
    dNode->kids['o' - 'a'] = doNode;
    catNode->isEnd = true;
    carNode->isEnd = true;
    doNode->isEnd = true;
    return root;
}

// Task: follow s from root and return the node it lands on, or nullptr if some
// edge along the way is missing. s contains only lowercase letters.
//   walk(root, "ca")  -> the "ca" node   (not null, isEnd == false)
//   walk(root, "cat") -> the "cat" node  (not null, isEnd == true)
//   walk(root, "cab") -> nullptr
//   walk(root, "")    -> root
TrieNode* walk(TrieNode* root, const string& s) {
    // TODO: step down one character at a time, bailing out on a missing edge
    // >>>
    TrieNode* node = root;
    for (char c : s) {
        int k = c - 'a';
        if (node->kids[k] == nullptr) return nullptr;
        node = node->kids[k];
    }
    return node;
    // <<<
    // STUB: return nullptr;
}

int main() {
    TrieNode* root = buildSample();

    TrieNode* cat = walk(root, "cat");
    EXPECT_TRUE(cat != nullptr && cat->isEnd);

    TrieNode* ca = walk(root, "ca");
    EXPECT_TRUE(ca != nullptr && !ca->isEnd);

    TrieNode* car = walk(root, "car");
    EXPECT_TRUE(car != nullptr && car->isEnd);

    EXPECT_TRUE(walk(root, "") == root);
    EXPECT_TRUE(walk(root, "cab") == nullptr);
    EXPECT_TRUE(walk(root, "cats") == nullptr);
    EXPECT_TRUE(walk(root, "x") == nullptr);

    TrieNode* dNode = walk(root, "d");
    EXPECT_TRUE(dNode != nullptr && !dNode->isEnd);
    CHECK_REPORT();
}
