// Exercise 206-2  --  reverse a list by rewiring the nodes you already have
//
// This is the O(n)-extra-space route: first collect every node pointer into a
// vector (written for you below), then walk the vector backwards and re-point
// every `next`. No node is created, no value is copied -- the same four nodes
// end up chained the other way round.
//
// Doing it this way once makes the in-place version easy to trust: rewiring a
// list means nothing more than assigning to `next`.
//
// TIPS
//   nodes.empty()                 an empty list gives an empty vector
//   nodes.back()                  the LAST node -- the new head
//   nodes.front()                 the FIRST node -- the new tail
//   nodes[i]->next = nodes[i - 1];
//                                 node i now points at its predecessor
//   nodes.front()->next = nullptr;
//                                 the new tail has to end the chain
//   for (int i = (int)nodes.size() - 1; i > 0; --i) { ... }
//                                 the cast keeps -Wall quiet; size() is unsigned
//
// Forgetting the `nullptr` on the new tail leaves the old first node pointing
// at the old second node, i.e. a cycle. listToVector stops after 10000 nodes
// instead of hanging, so you will see a huge wrong vector rather than a freeze.

#include "check.h"

vector<ListNode*> collectNodes(ListNode* head) {
    vector<ListNode*> res;
    while (head != nullptr) {
        res.push_back(head);
        head = head->next;
    }
    return res;
}

// Task: rewire these nodes so the list runs from the last one to the first one,
// and return the new head.
//   nodes of 1 -> 2 -> 3   becomes   3 -> 2 -> 1, returns the node holding 3
//   an empty vector        returns   nullptr
ListNode* relinkReversed(const vector<ListNode*>& nodes) {
    // TODO: point every node at its predecessor, end the chain, return the last
    // >>>
    if (nodes.empty()) return nullptr;
    for (int i = (int)nodes.size() - 1; i > 0; --i) {
        nodes[i]->next = nodes[i - 1];
    }
    nodes.front()->next = nullptr;
    return nodes.back();
    // <<<
    // STUB: return nullptr;
}

int main() {
    ListNode* a = buildList({1, 2, 3, 4});
    ListNode* ra = relinkReversed(collectNodes(a));
    EXPECT_EQ(listToVector(ra), vector<int>({4, 3, 2, 1}));

    ListNode* b = buildList({1, 2});
    ListNode* rb = relinkReversed(collectNodes(b));
    EXPECT_EQ(listToVector(rb), vector<int>({2, 1}));

    ListNode* c = buildList({7});
    ListNode* rc = relinkReversed(collectNodes(c));
    EXPECT_EQ(listToVector(rc), vector<int>({7}));

    ListNode* rd = relinkReversed(collectNodes(nullptr));
    EXPECT_EQ(listToVector(rd), vector<int>({}));

    freeList(ra);
    freeList(rb);
    freeList(rc);
    CHECK_REPORT();
}
