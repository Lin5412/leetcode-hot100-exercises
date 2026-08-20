// Exercise 141-1  --  build a cycle by hand
//
// A cycle is not a special data structure. It is an ordinary list whose last
// node points back at an earlier node instead of at nullptr. LeetCode never
// passes `pos` to your function -- it wires the cycle up itself before calling
// you -- so this exercise is how the test cases of solution.cpp come into being,
// and it is the fastest way to stop the word "cycle" from feeling abstract.
//
// TIPS
//   if (pos < 0) return;       pos < 0 means "no cycle": leave the list alone
//   ListNode* tail = head;
//   while (tail->next != nullptr) tail = tail->next;    walk to the last node
//   nodeAt(head, pos)          a check.h helper: the node at index pos, or
//                              nullptr if the list is shorter than that
//   tail->next = nodeAt(head, pos);
//
// Do the nodeAt lookup BEFORE you overwrite tail->next, or you will be walking
// a list you have already made endless.
//
// After this the list has no end, so anything that walks to nullptr never
// returns. listToVector in check.h stops after 10000 nodes on purpose, and the
// first assertion below uses exactly that to detect the cycle.

#include "check.h"

// Task: make the last node point at the node at index pos. pos < 0 means leave
// the list unchanged. `head` is assumed to be non-null.
void makeCycle(ListNode* head, int pos) {
    // TODO: find the last node, then hook it onto node number pos
    // >>>
    if (pos < 0) return;
    ListNode* target = nodeAt(head, pos);
    ListNode* tail = head;
    while (tail->next != nullptr) tail = tail->next;
    tail->next = target;
    // <<<
    // STUB: return;
}

int main() {
    ListNode* a = buildList({3, 2, 0, -4});
    makeCycle(a, 1);
    EXPECT_EQ((int)listToVector(a).size(), 10000);
    EXPECT_TRUE(nodeAt(a, 3)->next == nodeAt(a, 1));

    ListNode* b = buildList({1});
    makeCycle(b, 0);
    EXPECT_EQ((int)listToVector(b).size(), 10000);
    EXPECT_TRUE(b->next == b);

    ListNode* c = buildList({1, 2});
    makeCycle(c, -1);
    EXPECT_EQ(listToVector(c), vector<int>({1, 2}));

    // a and b are endless now, so freeList must not be called on them
    freeList(c);
    CHECK_REPORT();
}
