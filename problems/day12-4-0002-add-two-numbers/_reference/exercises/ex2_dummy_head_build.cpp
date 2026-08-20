// Exercise 2-2  --  building a new list with a sentinel ("dummy head")
//
// Appending to a list you are building has an annoying special case: the very
// first node has no predecessor to hang it on. The standard cure is a throwaway
// node that sits in front of the real list:
//
// TIPS
//   ListNode dummy;                    a real node, on the stack, val 0, next nullptr
//   ListNode* tail = &dummy;           tail always points at the last node so far
//   tail->next = new ListNode(x);      append
//   tail = tail->next;                 and move along
//   return dummy.next;                 the first REAL node; dummy is discarded
//
//   dummy is a plain object, so you write dummy.next with a dot, while tail is a
//   pointer and uses tail->next. Do not `delete` dummy: it was never new'd, it dies
//   with the function.
//
// With the sentinel, appending is always the same two lines. Without it, every
// append needs an `if (head == nullptr) head = node; else tail->next = node;`.
// You will use this pattern on essentially every list problem.

#include "check.h"

// Task: return a NEW list holding twice each value of the input, in the same
// order. The input list must not be modified.
//   doubleValues(buildList({1, 2, 3})) -> [2, 4, 6]
//   doubleValues(nullptr)              -> []
ListNode* doubleValues(ListNode* head) {
    // TODO: walk head, append one new node per value
    // >>>
    ListNode dummy;
    ListNode* tail = &dummy;
    for (ListNode* cur = head; cur != nullptr; cur = cur->next) {
        tail->next = new ListNode(cur->val * 2);
        tail = tail->next;
    }
    return dummy.next;
    // <<<
    // STUB: return nullptr;
}

int main() {
    ListNode* a = buildList({1, 2, 3});
    EXPECT_EQ(listToVector(doubleValues(a)), vector<int>({2, 4, 6}));
    EXPECT_EQ(listToVector(a), vector<int>({1, 2, 3}));

    ListNode* b = buildList({0});
    EXPECT_EQ(listToVector(doubleValues(b)), vector<int>({0}));

    ListNode* c = buildList({-3, 7});
    EXPECT_EQ(listToVector(doubleValues(c)), vector<int>({-6, 14}));

    EXPECT_EQ(listToVector(doubleValues(nullptr)), vector<int>({}));
    CHECK_REPORT();
}
