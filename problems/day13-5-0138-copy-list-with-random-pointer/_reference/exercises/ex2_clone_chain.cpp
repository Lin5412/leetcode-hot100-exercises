// Exercise 138-2  --  clone the next chain, and record who copied whom
//
// Half of problem 138: allocate one new node per original node, chain them up
// through `next`, and leave every `random` null for now. While doing it, fill a
// map from each original node to its copy. That map is what makes the second
// half trivial: once you know the copy of any original, a random pointer of the
// copy is just the copy of the original's random target.
//
// The chaining is exercise 21-1 again, dummy head and all. The only wrinkle is
// that Node has no default constructor -- LeetCode's version only declares
// Node(int) -- so the dummy needs a value: `Node dummy(0);`.
//
// `mapping` is passed by reference, so what you write into it stays visible to
// the caller after the function returns.
//
// TIPS
//   Node dummy(0);
//   Node* tail = &dummy;
//   Node* copy = new Node(cur->val);
//   mapping[cur] = copy;      original -> copy
//   tail->next = copy;
//   tail = copy;
//   return dummy.next;
//   for (Node* cur = head; cur != nullptr; cur = cur->next) { ... }

#include "check.h"

// Same as LeetCode's definition. Do not paste this part into LeetCode.
class Node {
public:
    int val;
    Node* next;
    Node* random;
    Node(int v) : val(v), next(nullptr), random(nullptr) {}
};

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

// Task: build the copy of the next chain, fill mapping with original -> copy,
// and return the head of the copy. Every random pointer of the copy stays null.
Node* cloneChain(Node* head, unordered_map<Node*, Node*>& mapping) {
    // TODO: one new node per original, dummy + tail to chain them, map as you go
    // >>>
    Node dummy(0);
    Node* tail = &dummy;
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        Node* copy = new Node(cur->val);
        mapping[cur] = copy;
        tail->next = copy;
        tail = copy;
    }
    return dummy.next;
    // <<<
    // STUB: return nullptr;
}

int main() {
    Node* a = buildRandomList({7, 13, 11}, {-1, 0, 2});
    unordered_map<Node*, Node*> m1;
    Node* copyA = cloneChain(a, m1);
    EXPECT_EQ(valuesOf(copyA), vector<int>({7, 13, 11}));
    EXPECT_EQ((int)m1.size(), 3);
    // the map must lead from an original to a DIFFERENT node holding the same value
    EXPECT_TRUE(m1.count(a) == 1 && m1.at(a) != a);
    EXPECT_TRUE(m1.count(a) == 1 && m1.at(a)->val == 7);
    // randoms are not this exercise's job
    EXPECT_TRUE(copyA != nullptr && copyA->random == nullptr);

    Node* b = buildRandomList({5}, {0});
    unordered_map<Node*, Node*> m2;
    EXPECT_EQ(valuesOf(cloneChain(b, m2)), vector<int>({5}));
    EXPECT_EQ((int)m2.size(), 1);

    unordered_map<Node*, Node*> m3;
    EXPECT_EQ(valuesOf(cloneChain(nullptr, m3)), vector<int>({}));
    EXPECT_EQ((int)m3.size(), 0);
    CHECK_REPORT();
}
