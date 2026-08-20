// Exercise 24-1  --  swap the two nodes that follow a given node
//
// Do not think of a swap as "exchange two nodes". Think of which pointers must
// end up pointing where. Before, with prev given:
//
//     prev -> a -> b -> rest
//
// after:
//
//     prev -> b -> a -> rest
//
// Exactly three pointers change: a->next, b->next, prev->next. Everything else
// in the list stays as it is. Order matters: the moment you overwrite a->next
// you can no longer reach `rest` through it, so copy both node addresses into
// local variables before touching anything.
//
// TIPS
//   ListNode* a = prev->next;
//   ListNode* b = a->next;
//   a->next = b->next;      a now points at rest
//   b->next = a;            b sits in front of a
//   prev->next = b;         and prev points at b
//   return a;               a is the LAST node of the swapped pair, so it is
//                           the `prev` of whichever pair comes next
//
// The caller guarantees that prev->next and prev->next->next both exist, so no
// null checks belong in here.

#include "check.h"

// Task: swap the two nodes after prev, return the one that ended up second.
//   prev -> 1 -> 2 -> 3 -> 4   becomes   prev -> 2 -> 1 -> 3 -> 4
//   and the returned node is the one holding 1.
ListNode* swapAfter(ListNode* prev) {
    // TODO: three assignments, in an order that does not lose `rest`
    // >>>
    ListNode* a = prev->next;
    ListNode* b = a->next;
    a->next = b->next;
    b->next = a;
    prev->next = b;
    return a;
    // <<<
    // STUB: return prev;
}

int main() {
    ListNode front;
    front.next = buildList({1, 2, 3, 4});
    ListNode* after1 = swapAfter(&front);
    EXPECT_EQ(listToVector(front.next), vector<int>({2, 1, 3, 4}));
    EXPECT_EQ(listToVector(after1), vector<int>({1, 3, 4}));

    ListNode front2;
    front2.next = buildList({7, 8});
    ListNode* after2 = swapAfter(&front2);
    EXPECT_EQ(listToVector(front2.next), vector<int>({8, 7}));
    EXPECT_EQ(listToVector(after2), vector<int>({7}));

    // prev does not have to be a dummy: here it is a real node of the list
    ListNode* head3 = buildList({1, 2, 3, 4, 5});
    ListNode* after3 = swapAfter(head3);
    EXPECT_EQ(listToVector(head3), vector<int>({1, 3, 2, 4, 5}));
    EXPECT_EQ(listToVector(after3), vector<int>({2, 4, 5}));

    freeList(front.next);
    freeList(front2.next);
    freeList(head3);
    CHECK_REPORT();
}
