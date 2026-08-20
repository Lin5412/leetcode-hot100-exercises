// Exercise 160-2  --  the same node, not the same value
//
// Two lists "intersect" when they contain literally the same node object: one
// block of memory that both chains point into. From that node on, the two lists
// are the same nodes in the same order, so if they intersect at all they must
// end at the same last node. Comparing the two tails is therefore a complete
// yes/no test for intersection, and it is the cheapest way to build the habit
// this problem is really about: `a == b` on two ListNode* compares ADDRESSES.
//
// Two separate lists that both read [1, 2] are not intersecting. Every value
// matches and every node differs.
//
// TIPS
//   while (p->next != nullptr) p = p->next;
//                                 walk to the last node; p must be non-null
//                                 before this loop runs
//   a == b                        true only if the two pointers hold the same
//                                 address, i.e. it is one and the same node
//   a->val == b->val              this is the comparison you do NOT want here
//
// Polarity check: an empty list has no last node, so it can intersect nothing.
// Return false for that, not true.

#include "check.h"

// Task: do the two lists end at the very same node?
bool sameLastNode(ListNode* a, ListNode* b) {
    // TODO: walk both to their last node, then compare the pointers
    // >>>
    if (a == nullptr || b == nullptr) return false;
    while (a->next != nullptr) a = a->next;
    while (b->next != nullptr) b = b->next;
    return a == b;
    // <<<
    // STUB: return false;
}

int main() {
    // listA = [4, 1] + shared, listB = [5, 6, 1] + shared, shared = [8, 4, 5]
    ListNode* shared = buildList({8, 4, 5});
    ListNode* a = buildList({4, 1});
    nodeAt(a, 1)->next = shared;
    ListNode* b = buildList({5, 6, 1});
    nodeAt(b, 2)->next = shared;
    EXPECT_TRUE(sameLastNode(a, b));
    EXPECT_TRUE(sameLastNode(a, shared));
    EXPECT_TRUE(sameLastNode(a, a));

    // no intersection
    ListNode* c = buildList({2, 6, 4});
    ListNode* d = buildList({1, 5});
    EXPECT_FALSE(sameLastNode(c, d));

    // equal values, different nodes
    ListNode* e = buildList({1, 2});
    ListNode* f = buildList({1, 2});
    EXPECT_FALSE(sameLastNode(e, f));

    EXPECT_FALSE(sameLastNode(a, nullptr));
    EXPECT_FALSE(sameLastNode(nullptr, nullptr));

    freeList(c);
    freeList(d);
    freeList(e);
    freeList(f);
    CHECK_REPORT();
}
