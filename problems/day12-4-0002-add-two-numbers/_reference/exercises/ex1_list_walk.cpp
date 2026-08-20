// Exercise 2-1  --  walking a singly linked list
//
// This is your first linked list problem here. The node type is the one LeetCode
// comments out at the top of every list problem, and check.h defines it for you:
//
//   struct ListNode {
//       int val;
//       ListNode* next;
//       ListNode() : val(0), next(nullptr) {}
//       ListNode(int x) : val(x), next(nullptr) {}
//       ListNode(int x, ListNode* next) : val(x), next(next) {}
//   };
//
// TIPS
//   ListNode* cur = head;
//   while (cur != nullptr) { ... cur = cur->next; }     the standard walk
//   cur->val        the value; `cur->val` is shorthand for `(*cur).val`
//   cur->next       the next node, nullptr at the end of the list
//   An empty list is head == nullptr. Never write cur->val without knowing cur
//   is not nullptr.
//
// Building and reading lists in the tests (both come from check.h):
//   ListNode* head = buildList({1, 2, 3});      allocates three nodes
//   listToVector(head) -> vector<int>{1, 2, 3}  reads them back
// Always assert on listToVector(...), never on the pointer itself.

#include "check.h"

// Task 1: how many nodes are in the list?
//   lengthOf(buildList({1, 2, 3})) -> 3
//   lengthOf(nullptr)              -> 0
int lengthOf(ListNode* head) {
    // TODO: walk to the end, counting
    // >>>
    int n = 0;
    for (ListNode* cur = head; cur != nullptr; cur = cur->next) ++n;
    return n;
    // <<<
    // STUB: return -1;
}

// Task 2: the value of the node at position index, counting from 0.
// Return -1 when the list is too short -- do not walk off the end.
//   valueAt(buildList({4, 5, 6}), 1) -> 5
//   valueAt(buildList({4, 5, 6}), 9) -> -1
int valueAt(ListNode* head, int index) {
    // TODO: step index times, but stop if you run out of nodes first
    // >>>
    ListNode* cur = head;
    while (cur != nullptr && index > 0) {
        cur = cur->next;
        --index;
    }
    if (cur == nullptr) return -1;
    return cur->val;
    // <<<
    // STUB: return 0;
}

int main() {
    ListNode* a = buildList({1, 2, 3});
    EXPECT_EQ(lengthOf(a), 3);
    EXPECT_EQ(lengthOf(nullptr), 0);
    ListNode* single = buildList({9});
    EXPECT_EQ(lengthOf(single), 1);

    ListNode* b = buildList({4, 5, 6});
    EXPECT_EQ(valueAt(b, 0), 4);
    EXPECT_EQ(valueAt(b, 2), 6);
    EXPECT_EQ(valueAt(b, 9), -1);
    EXPECT_EQ(valueAt(nullptr, 0), -1);

    freeList(a);
    freeList(b);
    freeList(single);
    CHECK_REPORT();
}
