// Exercise 21-2  --  move the existing nodes instead of allocating new ones
//
// Same dummy + tail skeleton as exercise 1, but now nothing is allocated: the
// nodes of the two input lists are re-hooked into one list. Interleave them,
// one from a, one from b, until one of the two runs out.
//
//   a = [1, 3, 5], b = [2, 4]  ->  [1, 2, 3, 4, 5]
//
// The last step is the trick worth remembering. When the loop stops, at most
// one list still has nodes, and that leftover is ALREADY a correct list, so it
// gets hooked on in a single assignment instead of node by node.
//
// TIPS
//   ListNode dummy;
//   ListNode* tail = &dummy;
//   while (a != nullptr && b != nullptr) { ... }
//   tail->next = a;      hook on the node that a points at
//   tail = a;            that node is the last one now
//   a = a->next;         a moves on inside its own list
//   tail->next = (a != nullptr) ? a : b;    after the loop: whatever is left
//   return dummy.next;
//
// `cond ? x : y` is the conditional operator: the value is x when cond is true
// and y otherwise. An if / else writing tail->next twice is just as good.
//
// Order matters inside the loop: read a->next only while a->next still means
// what you think. Hook the node on first, then move the source pointer.

#include "check.h"

// Task: one list taking nodes alternately from a and b, a first.
//   a = [1, 3, 5], b = [2, 4]  ->  [1, 2, 3, 4, 5]
//   a = [1],       b = [2, 3, 4] -> [1, 2, 3, 4]
//   a = [],        b = [7, 8]  ->  [7, 8]
ListNode* alternate(ListNode* a, ListNode* b) {
    // TODO: dummy + tail, take one node from each list per round
    // >>>
    ListNode dummy;
    ListNode* tail = &dummy;
    while (a != nullptr && b != nullptr) {
        tail->next = a;
        tail = a;
        a = a->next;
        tail->next = b;
        tail = b;
        b = b->next;
    }
    tail->next = (a != nullptr) ? a : b;
    return dummy.next;
    // <<<
    // STUB: return nullptr;
}

int main() {
    ListNode* a1 = buildList({1, 3, 5});
    ListNode* b1 = buildList({2, 4});
    EXPECT_EQ(listToVector(alternate(a1, b1)), vector<int>({1, 2, 3, 4, 5}));

    ListNode* a2 = buildList({1});
    ListNode* b2 = buildList({2, 3, 4});
    EXPECT_EQ(listToVector(alternate(a2, b2)), vector<int>({1, 2, 3, 4}));

    ListNode* b3 = buildList({7, 8});
    EXPECT_EQ(listToVector(alternate(nullptr, b3)), vector<int>({7, 8}));

    EXPECT_EQ(listToVector(alternate(nullptr, nullptr)), vector<int>({}));
    CHECK_REPORT();
}
