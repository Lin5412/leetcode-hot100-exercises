// Exercise 25-1  --  reverse a whole list with three pointers
//
// The one linked list routine worth memorising. Walk the list once and flip the
// next pointer of every node so it points backwards. The catch: flipping a
// node's next pointer destroys the only way forward, so you save the next node
// first. Three pointers, and the loop body is always the same four lines:
//
//     nxt = cur->next;      save the way forward
//     cur->next = prev;     flip this node
//     prev = cur;           both pointers step forward
//     cur = nxt;
//
// Start with prev = nullptr (the old head must end up pointing at nothing) and
// cur = head. When cur becomes nullptr, prev sits on the last node visited,
// which is the new head.
//
// Notice what happened to the ORIGINAL head: it is now the LAST node of the
// reversed list. Exercise 3 lives on that fact.
//
// TIPS
//   ListNode* prev = nullptr;
//   ListNode* cur = head;
//   while (cur != nullptr) { ... }
//   ListNode* nxt = cur->next;
//   return prev;
//
// Call the local one `nxt`. Naming it `next` next to the field `cur->next` is
// how you end up reading your own code wrong.

#include "check.h"

// Task: the same nodes, in the opposite order.
//   [1, 2, 3, 4, 5] -> [5, 4, 3, 2, 1]
//   []              -> []
ListNode* reverseAll(ListNode* head) {
    // TODO: the three pointer walk
    // >>>
    ListNode* prev = nullptr;
    ListNode* cur = head;
    while (cur != nullptr) {
        ListNode* nxt = cur->next;
        cur->next = prev;
        prev = cur;
        cur = nxt;
    }
    return prev;
    // <<<
    // STUB: return head;
}

int main() {
    ListNode* a = buildList({1, 2, 3, 4, 5});
    EXPECT_EQ(listToVector(reverseAll(a)), vector<int>({5, 4, 3, 2, 1}));
    // a is the tail of the reversed list now, so it ends the list on its own
    EXPECT_EQ(listToVector(a), vector<int>({1}));

    ListNode* b = buildList({1, 2});
    EXPECT_EQ(listToVector(reverseAll(b)), vector<int>({2, 1}));

    ListNode* c = buildList({7});
    EXPECT_EQ(listToVector(reverseAll(c)), vector<int>({7}));

    EXPECT_EQ(listToVector(reverseAll(nullptr)), vector<int>({}));
    CHECK_REPORT();
}
