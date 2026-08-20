// Exercise 146-1  --  a doubly linked list with two sentinels
//
// You implemented one of these in CS225, so the data structure is not the news
// here. What matters here is the sentinel trick and the exact order of the
// four assignments, because the LRU cache does nothing else all day.
//
// The list has a permanent `head` node and a permanent `tail` node that never
// hold real data. The real nodes live strictly between them:
//
//     head <-> n1 <-> n2 <-> n3 <-> tail
//
// Every real node therefore has a genuine `prev` and a genuine `next`. Nothing
// is ever null, so unlinking a node needs no special case for "it was the first
// one" or "it was the last one". That is the entire point of sentinels, and the
// reason the LRU cache reaches O(1) with no branching.
//
// TIPS  --  unlinking `node` from between its two neighbours
//   node->prev->next = node->next;
//   node->next->prev = node->prev;
//   The node itself keeps its stale prev/next pointers. That is fine, since
//   every use here re-links it immediately.
//
// TIPS  --  inserting `node` directly after `head`
//   node->next = head->next;
//   node->prev = head;
//   head->next->prev = node;
//   head->next = node;
//   The order is not free. `head->next` is overwritten by the last line, so
//   every read of the OLD `head->next` has to happen before it.
//
// keysOf below is written for you: it walks from head to tail and reports the
// keys it passes, most-recently-inserted first. It gives up after 1000 nodes,
// so a mis-linked cycle shows up as a huge vector instead of a hang.

#include "check.h"

struct Node {
    int key;
    int value;
    Node* prev;
    Node* next;
    Node(int k, int v) : key(k), value(v), prev(nullptr), next(nullptr) {}
};

vector<int> keysOf(Node* head, Node* tail) {
    vector<int> res;
    Node* p = head->next;
    for (int i = 0; p != tail && p != nullptr && i < 1000; ++i) {
        res.push_back(p->key);
        p = p->next;
    }
    return res;
}

// Task 1: unlink `node` from the list it currently sits in.
void detach(Node* node) {
    // TODO: two assignments, from the TIPS above
    // >>>
    node->prev->next = node->next;
    node->next->prev = node->prev;
    // <<<
    // STUB: return;
}

// Task 2: insert `node` immediately after the sentinel `head`.
void pushFront(Node* head, Node* node) {
    // TODO: four assignments, in an order that does not lose head->next
    // >>>
    node->next = head->next;
    node->prev = head;
    head->next->prev = node;
    head->next = node;
    // <<<
    // STUB: return;
}

int main() {
    Node* head = new Node(0, 0);
    Node* tail = new Node(0, 0);
    head->next = tail;
    tail->prev = head;

    Node* a = new Node(1, 10);
    Node* b = new Node(2, 20);
    Node* c = new Node(3, 30);

    pushFront(head, a);
    pushFront(head, b);
    pushFront(head, c);
    EXPECT_EQ(keysOf(head, tail), vector<int>({3, 2, 1}));

    detach(b);
    EXPECT_EQ(keysOf(head, tail), vector<int>({3, 1}));

    pushFront(head, b);
    EXPECT_EQ(keysOf(head, tail), vector<int>({2, 3, 1}));

    // tail->prev is always the least recently used real node
    EXPECT_EQ(tail->prev->key, 1);
    detach(tail->prev);
    EXPECT_EQ(keysOf(head, tail), vector<int>({2, 3}));

    detach(head->next);
    EXPECT_EQ(keysOf(head, tail), vector<int>({3}));

    detach(head->next);
    EXPECT_EQ(keysOf(head, tail), vector<int>({}));

    CHECK_REPORT();
}
