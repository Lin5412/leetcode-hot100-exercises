// Exercise 138-1  --  a pointer is a perfectly good hash key
//
// This problem does not use ListNode. It uses LeetCode's Node, which carries a
// second pointer named `random` that may point at ANY node of the list, or at
// nothing. The class is defined below because check.h does not know about it;
// on LeetCode it already exists, so do not paste it back.
//
// The reason a hash map is the natural tool here: `random` gives you a node
// ADDRESS, and what you almost always want is "which node is that" -- an index,
// or the copy that corresponds to it. A map keyed by the pointer itself answers
// that in O(1). Pointer keys need no work from you: unordered_map hashes the
// address.
//
// Two passes are needed, and that is the point of the exercise. `random` may point
// forward, at a node you have not numbered yet, so pass one numbers every node
// and only then can pass two look anything up.
//
// TIPS
//   unordered_map<Node*, int> pos;
//   pos[cur] = i;             insert or overwrite
//   pos.at(node)              the value for a key, throws if the key is absent
//   pos.count(node)           1 if present, 0 if not
//   int i = 0;  ...  ++i;     number the nodes as you walk them
//   for (Node* cur = head; cur != nullptr; cur = cur->next) { ... }
//   res.push_back(-1);        the answer for a null random pointer

#include "check.h"

// Same as LeetCode's definition. Do not paste this part into LeetCode.
class Node {
public:
    int val;
    Node* next;
    Node* random;
    Node(int v) : val(v), next(nullptr), random(nullptr) {}
};

// Test helper: vals[i] is the value of node i, randomIdx[i] is the index its
// random points at, or -1 for none.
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

// Task: for every node in order, the index of the node its random points at,
// or -1 when it points at nothing.
//   values  [7, 13, 11, 10, 1] with randoms [none, 0, 4, 2, 0]
//   ->      [-1, 0, 4, 2, 0]
vector<int> randomIndices(Node* head) {
    // TODO: pass one numbers the nodes, pass two reads the random pointers
    // >>>
    unordered_map<Node*, int> pos;
    int i = 0;
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        pos[cur] = i;
        ++i;
    }
    vector<int> res;
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->random == nullptr) {
            res.push_back(-1);
        } else {
            res.push_back(pos.at(cur->random));
        }
    }
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    Node* a = buildRandomList({7, 13, 11, 10, 1}, {-1, 0, 4, 2, 0});
    EXPECT_EQ(randomIndices(a), vector<int>({-1, 0, 4, 2, 0}));
    EXPECT_EQ(valuesOf(a), vector<int>({7, 13, 11, 10, 1}));

    Node* b = buildRandomList({1, 2}, {1, 1});
    EXPECT_EQ(randomIndices(b), vector<int>({1, 1}));

    Node* c = buildRandomList({3, 3, 3}, {-1, 0, -1});
    EXPECT_EQ(randomIndices(c), vector<int>({-1, 0, -1}));

    EXPECT_EQ(randomIndices(nullptr), vector<int>({}));
    CHECK_REPORT();
}
