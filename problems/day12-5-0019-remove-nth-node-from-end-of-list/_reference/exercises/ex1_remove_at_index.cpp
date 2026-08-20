// Exercise 19-1  --  deleting a node, and the sentinel that makes the head ordinary
//
// A singly linked list gives you no way back, so you can only unlink a node if you
// are holding its PREDECESSOR. Every deletion walk therefore stops one node early.
// And the head has no predecessor at all -- unless you invent one:
//
// TIPS
//   ListNode dummy(0, head);      a node whose next IS the real head
//   ListNode* prev = &dummy;      now every node in the list has a predecessor
//   for (int i = 0; i < index; ++i) prev = prev->next;    stop one node early
//   ListNode* victim = prev->next;
//   prev->next = victim->next;    unlink
//   delete victim;                LeetCode does not check this, but it is correct C++
//   return dummy.next;            re-read the head: it may itself have been deleted
//
//   ListNode dummy(0, head); uses the two-argument constructor (value, next).
//   dummy is an object (dot), prev is a pointer (arrow). Never delete &dummy.
//
// The order matters: read victim->next BEFORE delete victim. After the delete the
// node is gone and reading its fields is undefined behaviour.

#include "check.h"

// Task: remove the node at position index, counting from 0, and return the head
// of the resulting list. index is always valid (0 <= index < length).
//   removeAtIndex(buildList({1, 2, 3, 4}), 0) -> [2, 3, 4]
//   removeAtIndex(buildList({1, 2, 3, 4}), 3) -> [1, 2, 3]
//   removeAtIndex(buildList({7}), 0)          -> []
ListNode* removeAtIndex(ListNode* head, int index) {
    // TODO: walk prev to the predecessor, unlink, return the new head
    // >>>
    ListNode dummy(0, head);
    ListNode* prev = &dummy;
    for (int i = 0; i < index; ++i) prev = prev->next;
    ListNode* victim = prev->next;
    prev->next = victim->next;
    delete victim;
    return dummy.next;
    // <<<
    // STUB: return head;
}

int main() {
    ListNode* a = buildList({1, 2, 3, 4});
    EXPECT_EQ(listToVector(removeAtIndex(a, 0)), vector<int>({2, 3, 4}));

    ListNode* b = buildList({1, 2, 3, 4});
    EXPECT_EQ(listToVector(removeAtIndex(b, 3)), vector<int>({1, 2, 3}));

    ListNode* c = buildList({1, 2, 3, 4});
    EXPECT_EQ(listToVector(removeAtIndex(c, 1)), vector<int>({1, 3, 4}));

    ListNode* d = buildList({7});
    EXPECT_EQ(listToVector(removeAtIndex(d, 0)), vector<int>({}));

    ListNode* e = buildList({8, 9});
    EXPECT_EQ(listToVector(removeAtIndex(e, 1)), vector<int>({8}));
    CHECK_REPORT();
}
