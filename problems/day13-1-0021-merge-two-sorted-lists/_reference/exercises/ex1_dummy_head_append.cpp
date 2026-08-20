// Exercise 21-1  --  the dummy head, the one idiom every linked list problem uses
//
// Building a list means appending at its end, and appending needs the node that
// comes BEFORE the new one. The first node has none, so a naive append loop
// needs a special case for the very first append, and that special case is
// where linked list code usually breaks.
//
// The fix is a fake node that lives on the stack and never belongs to the
// answer. You keep a `tail` pointer at the last node built so far; at the start
// tail points at the fake node. Every append is then the same two lines, the
// first one included, and the real head is `dummy.next` at the end.
//
// TIPS
//   ListNode dummy;                 a real object on the stack: val 0, next null
//   ListNode* tail = &dummy;        `&` takes its address
//   tail->next = new ListNode(x);   allocate a node holding x and hook it on
//   tail = tail->next;              that node is the last one now
//   return dummy.next;              dummy is an object, so `.` and not `->`
//
//   for (ListNode* cur = head; cur != nullptr; cur = cur->next) { ... }
//                                   the standard walk over a list
//   cur->val % 2 == 0               the even test
//
// `new ListNode(x)` makes a BRAND NEW node. Exercise 2 does the opposite: it moves
// the nodes that already exist.

#include "check.h"

// Task: a new list holding the even values of `head`, in the same order.
//   [1, 2, 3, 4, 6] -> [2, 4, 6]
//   [1, 3, 5]       -> []
ListNode* evenValues(ListNode* head) {
    // TODO: dummy + tail, append a new node for every even value
    // >>>
    ListNode dummy;
    ListNode* tail = &dummy;
    for (ListNode* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->val % 2 == 0) {
            tail->next = new ListNode(cur->val);
            tail = tail->next;
        }
    }
    return dummy.next;
    // <<<
    // STUB: return nullptr;
}

int main() {
    ListNode* a = buildList({1, 2, 3, 4, 6});
    ListNode* b = buildList({1, 3, 5});
    ListNode* c = buildList({2});
    EXPECT_EQ(listToVector(evenValues(a)), vector<int>({2, 4, 6}));
    EXPECT_EQ(listToVector(evenValues(b)), vector<int>({}));
    EXPECT_EQ(listToVector(evenValues(c)), vector<int>({2}));
    EXPECT_EQ(listToVector(evenValues(nullptr)), vector<int>({}));
    // the input must come out untouched: you copied values, you did not move nodes
    EXPECT_EQ(listToVector(a), vector<int>({1, 2, 3, 4, 6}));
    freeList(a);
    freeList(b);
    freeList(c);
    CHECK_REPORT();
}
