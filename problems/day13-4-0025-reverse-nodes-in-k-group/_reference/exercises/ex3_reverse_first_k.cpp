// Exercise 25-3  --  reverse exactly the first k nodes, keep the rest attached
//
//     head = 1 -> 2 -> 3 -> 4 -> 5,  k = 3
//     after:      3 -> 2 -> 1 -> 4 -> 5,  and the function returns node 3
//
// Two changes from exercise 1. First, the loop runs k times instead of running to
// the end, so when it stops `cur` sits exactly on the first node you did NOT
// reverse. Second, the reversed block must be joined back to that rest.
//
// Which node is the end of the reversed block? The node the caller passed in.
// Exercise 1 already showed it: reversing turns the old head into the last node.
// So one extra line after the loop does the joining:
//
//     head->next = cur;
//
// And that also means you never need to return the block's tail separately --
// it is the pointer the caller already holds.
//
// The caller guarantees the list has at least k nodes (that is what exercise 2 is
// for), so no null checks belong in here.
//
// TIPS
//   ListNode* prev = nullptr;
//   ListNode* cur = head;
//   for (int i = 0; i < k; ++i) {
//       ListNode* nxt = cur->next;      the same four lines as exercise 1
//       ...
//   }
//   head->next = cur;
//   return prev;

#include "check.h"

// Task: reverse the first k nodes in place, return the new head of the list.
//   [1, 2, 3, 4, 5], k = 3 -> [3, 2, 1, 4, 5]
//   [1, 2],          k = 2 -> [2, 1]
ListNode* reverseFirstK(ListNode* head, int k) {
    // TODO: exercise 1's walk, stopped after k steps, then joined to the rest
    // >>>
    ListNode* prev = nullptr;
    ListNode* cur = head;
    for (int i = 0; i < k; ++i) {
        ListNode* nxt = cur->next;
        cur->next = prev;
        prev = cur;
        cur = nxt;
    }
    head->next = cur;
    return prev;
    // <<<
    // STUB: return head;
}

int main() {
    ListNode* a = buildList({1, 2, 3, 4, 5});
    EXPECT_EQ(listToVector(reverseFirstK(a, 3)), vector<int>({3, 2, 1, 4, 5}));
    // a is the tail of the reversed block, so what hangs off it is the rest
    EXPECT_EQ(listToVector(a), vector<int>({1, 4, 5}));

    ListNode* b = buildList({1, 2});
    EXPECT_EQ(listToVector(reverseFirstK(b, 2)), vector<int>({2, 1}));

    ListNode* c = buildList({1, 2, 3, 4, 5});
    EXPECT_EQ(listToVector(reverseFirstK(c, 5)), vector<int>({5, 4, 3, 2, 1}));

    ListNode* d = buildList({8, 9, 10});
    EXPECT_EQ(listToVector(reverseFirstK(d, 1)), vector<int>({8, 9, 10}));

    CHECK_REPORT();
}
