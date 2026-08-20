// Exercise 19-2  --  two pointers separated by a fixed gap
//
// You cannot count from the end of a singly linked list. But if two pointers walk
// together n apart, then when the front one falls off the end the back one is
// exactly n nodes from the end:
//
//   [1] [2] [3] [4] [5] nullptr
//    ^           ^
//   slow        fast          gap = 3, and slow is the 3rd node counted from 5
//
// TIPS
//   ListNode* fast = head;
//   for (int i = 0; i < n; ++i) {
//       if (fast == nullptr) return -1;      the list was shorter than n
//       fast = fast->next;
//   }
//   ListNode* slow = head;
//   while (fast != nullptr) { fast = fast->next; slow = slow->next; }
//
// Only the first loop can run off the end, so that is the only place that needs a
// guard. Get the gap off by one and everything still runs -- it just answers about
// the wrong node, which is why the tests below check both ends of the list.

#include "check.h"

// Task: the value of the n-th node counted from the end, where n == 1 is the last
// node. Return -1 if the list has fewer than n nodes.
//   valueNthFromEnd(buildList({1, 2, 3, 4, 5}), 1) -> 5
//   valueNthFromEnd(buildList({1, 2, 3, 4, 5}), 5) -> 1
//   valueNthFromEnd(buildList({1, 2, 3, 4, 5}), 6) -> -1
int valueNthFromEnd(ListNode* head, int n) {
    // TODO: open the gap first, then walk both pointers together
    // >>>
    ListNode* fast = head;
    for (int i = 0; i < n; ++i) {
        if (fast == nullptr) return -1;
        fast = fast->next;
    }
    ListNode* slow = head;
    while (fast != nullptr) {
        fast = fast->next;
        slow = slow->next;
    }
    return slow->val;
    // <<<
    // STUB: return 0;
}

int main() {
    ListNode* a = buildList({1, 2, 3, 4, 5});
    EXPECT_EQ(valueNthFromEnd(a, 1), 5);
    EXPECT_EQ(valueNthFromEnd(a, 2), 4);
    EXPECT_EQ(valueNthFromEnd(a, 5), 1);
    EXPECT_EQ(valueNthFromEnd(a, 6), -1);

    ListNode* b = buildList({42});
    EXPECT_EQ(valueNthFromEnd(b, 1), 42);
    EXPECT_EQ(valueNthFromEnd(b, 2), -1);
    EXPECT_EQ(valueNthFromEnd(nullptr, 1), -1);

    freeList(a);
    freeList(b);
    CHECK_REPORT();
}
