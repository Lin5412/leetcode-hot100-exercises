// Exercise 206-1  --  building a list by always inserting at the FRONT
//
// Appending to a list needs a tail pointer. Prepending needs nothing: the new
// node points at whatever the old head was, and then it becomes the head.
//
//     node->next = head;
//     head = node;
//
// Those two lines are the whole idea behind reversing a list. Read them as
// "this node now sits in front of everything built so far". If you feed the
// values in their original order, the list you get out is reversed.
//
// TIPS
//   ListNode* head = nullptr;      an empty list is just a null pointer
//   ListNode* node = new ListNode(x);
//                                 one fresh node holding x, next == nullptr
//   node->next = head;            hook the rest of the list behind it
//   head = node;                  the new node is the head from now on
//   for (int x : values) { ... }  range-for over the vector
//
// Order matters: writing `head = node;` before `node->next = head;` makes the
// node point at itself and the list disappears.

#include "check.h"

// Task: build a linked list out of `values`, in the OPPOSITE order.
//   buildReversed([1, 2, 3]) -> the list 3 -> 2 -> 1
//   buildReversed([])        -> nullptr
ListNode* buildReversed(const vector<int>& values) {
    // TODO: walk the vector forward, prepending each value
    // >>>
    ListNode* head = nullptr;
    for (int x : values) {
        ListNode* node = new ListNode(x);
        node->next = head;
        head = node;
    }
    return head;
    // <<<
    // STUB: return nullptr;
}

int main() {
    vector<int> v1 = {1, 2, 3};
    vector<int> v2 = {4, 2, 1, 3};
    vector<int> v3 = {9};
    vector<int> v4 = {};

    ListNode* a = buildReversed(v1);
    EXPECT_EQ(listToVector(a), vector<int>({3, 2, 1}));
    ListNode* b = buildReversed(v2);
    EXPECT_EQ(listToVector(b), vector<int>({3, 1, 2, 4}));
    ListNode* c = buildReversed(v3);
    EXPECT_EQ(listToVector(c), vector<int>({9}));
    ListNode* d = buildReversed(v4);
    EXPECT_EQ(listToVector(d), vector<int>({}));

    freeList(a);
    freeList(b);
    freeList(c);
    freeList(d);
    CHECK_REPORT();
}
