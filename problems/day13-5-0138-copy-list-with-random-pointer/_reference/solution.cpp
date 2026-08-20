// 138. Copy List with Random Pointer
// https://leetcode.com/problems/copy-list-with-random-pointer/
//
// Fill in the method body, run `.\tools\run.ps1 138 solution`, then paste ONLY
// the `class Solution { ... };` block into LeetCode -- not the Node class above
// it and not the main below it. LeetCode already defines Node; pasting it again
// is a compile error there.
//
// Exercise 2 gives you the first pass and the map. The second pass is three lines:
// walk both lists, or walk the original and look its copy up, and set
//     copy->random = mapping[original->random]
// with the null case handled.

#include "check.h"

// Same as LeetCode's definition. Do not paste this part into LeetCode.
class Node {
public:
    int val;
    Node* next;
    Node* random;
    Node(int v) : val(v), next(nullptr), random(nullptr) {}
};

class Solution {
public:
    Node* copyRandomList(Node* head) {
        // TODO: pass one clones the chain into a map, pass two sets the randoms
        // >>>
        unordered_map<Node*, Node*> mapping;
        Node dummy(0);
        Node* tail = &dummy;
        for (Node* cur = head; cur != nullptr; cur = cur->next) {
            Node* copy = new Node(cur->val);
            mapping[cur] = copy;
            tail->next = copy;
            tail = copy;
        }
        for (Node* cur = head; cur != nullptr; cur = cur->next) {
            if (cur->random != nullptr) {
                mapping.at(cur)->random = mapping.at(cur->random);
            }
        }
        return dummy.next;
        // <<<
        // STUB: return nullptr;
    }
};

// ---------------------------------------------------------------- test helpers

Node* buildRandomList(const vector<int>& vals, const vector<int>& randomIdx) {
    vector<Node*> nodes;
    for (int v : vals) nodes.push_back(new Node(v));
    for (size_t i = 0; i + 1 < nodes.size(); ++i) nodes[i]->next = nodes[i + 1];
    for (size_t i = 0; i < nodes.size(); ++i) {
        if (randomIdx[i] >= 0) nodes[i]->random = nodes[randomIdx[i]];
    }
    return nodes.empty() ? nullptr : nodes[0];
}

vector<int> valuesOf(Node* head) {
    vector<int> res;
    for (Node* cur = head; cur != nullptr; cur = cur->next) res.push_back(cur->val);
    return res;
}

vector<int> randomIndices(Node* head) {
    unordered_map<Node*, int> pos;
    int i = 0;
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        pos[cur] = i;
        ++i;
    }
    vector<int> res;
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        res.push_back(cur->random == nullptr ? -1 : pos.at(cur->random));
    }
    return res;
}

// True when the two lists share no node at all: that is what "deep copy" means.
bool disjoint(Node* a, Node* b) {
    unordered_set<Node*> seen;
    for (Node* cur = a; cur != nullptr; cur = cur->next) seen.insert(cur);
    for (Node* cur = b; cur != nullptr; cur = cur->next) {
        if (seen.count(cur) > 0) return false;
    }
    return true;
}

int main() {
    Solution s;

    Node* a = buildRandomList({7, 13, 11, 10, 1}, {-1, 0, 4, 2, 0});
    Node* copyA = s.copyRandomList(a);
    EXPECT_EQ(valuesOf(copyA), vector<int>({7, 13, 11, 10, 1}));
    EXPECT_EQ(randomIndices(copyA), vector<int>({-1, 0, 4, 2, 0}));
    EXPECT_TRUE(disjoint(a, copyA));

    Node* b = buildRandomList({1, 2}, {1, 1});
    Node* copyB = s.copyRandomList(b);
    EXPECT_EQ(valuesOf(copyB), vector<int>({1, 2}));
    EXPECT_EQ(randomIndices(copyB), vector<int>({1, 1}));
    EXPECT_TRUE(disjoint(b, copyB));

    Node* c = buildRandomList({3, 3, 3}, {-1, 0, -1});
    Node* copyC = s.copyRandomList(c);
    EXPECT_EQ(valuesOf(copyC), vector<int>({3, 3, 3}));
    EXPECT_EQ(randomIndices(copyC), vector<int>({-1, 0, -1}));

    EXPECT_EQ(valuesOf(s.copyRandomList(nullptr)), vector<int>({}));
    CHECK_REPORT();
}
