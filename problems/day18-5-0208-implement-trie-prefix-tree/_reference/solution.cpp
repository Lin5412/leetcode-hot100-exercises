// 208. Implement Trie (Prefix Tree)
// https://leetcode.com/problems/implement-trie-prefix-tree/
//
// A design problem: LeetCode does not ask for one function, it constructs your
// class and then calls its methods in some order. There are FOUR blanks below
// (walk, insert, search, startsWith), each with its own TODO.
//
// Run `.\tools\run.ps1 208 solution`, then paste BOTH `struct TrieNode` and
// `class Trie` (not the main below) into LeetCode.

#include "check.h"

// Exercise 1's node, given. `root` below is a TrieNode value, not a pointer, so
// there is nothing to allocate in the constructor and no null root to guard.
struct TrieNode {
    TrieNode* kids[26] = {};
    bool isEnd = false;
};

class Trie {
public:
    Trie() {}

    void insert(string word) {
        // TODO: exercise 3
        // >>>
        TrieNode* node = &root;
        for (char c : word) {
            int k = c - 'a';
            if (node->kids[k] == nullptr) node->kids[k] = new TrieNode();
            node = node->kids[k];
        }
        node->isEnd = true;
        // <<<
        // STUB: (void)word;
    }

    bool search(string word) {
        // TODO: walk, then ask whether a word ENDS on the node you landed on
        // >>>
        TrieNode* node = walk(word);
        return node != nullptr && node->isEnd;
        // <<<
        // STUB: return word.empty();
    }

    bool startsWith(string prefix) {
        // TODO: walk, and the landing itself is the answer
        // >>>
        return walk(prefix) != nullptr;
        // <<<
        // STUB: return !prefix.empty();
    }

private:
    TrieNode root;

    // Exercise 2: the node reached by following s from the root, or nullptr when
    // some edge on the way is missing.
    TrieNode* walk(const string& s) {
        // TODO: exercise 2, starting from &root
        // >>>
        TrieNode* node = &root;
        for (char c : s) {
            int k = c - 'a';
            if (node->kids[k] == nullptr) return nullptr;
            node = node->kids[k];
        }
        return node;
        // <<<
        // STUB: return nullptr;
    }
};

int main() {
    Trie t;
    t.insert("apple");
    EXPECT_TRUE(t.search("apple"));
    EXPECT_FALSE(t.search("app"));
    EXPECT_TRUE(t.startsWith("app"));
    EXPECT_TRUE(t.startsWith("apple"));
    EXPECT_FALSE(t.startsWith("apply"));
    t.insert("app");
    EXPECT_TRUE(t.search("app"));
    EXPECT_FALSE(t.search("appl"));
    EXPECT_FALSE(t.search("banana"));
    EXPECT_FALSE(t.startsWith("b"));

    Trie u;
    EXPECT_FALSE(u.search("a"));
    EXPECT_FALSE(u.startsWith("a"));
    u.insert("a");
    EXPECT_TRUE(u.search("a"));
    EXPECT_TRUE(u.startsWith("a"));
    u.insert("ab");
    EXPECT_TRUE(u.search("a"));
    EXPECT_TRUE(u.search("ab"));
    CHECK_REPORT();
}
