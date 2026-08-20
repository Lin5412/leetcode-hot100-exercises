// Exercise 148-2  --  merge two sorted lists (the #21 pattern, one more time)
//
// This is the other half of merge sort, and you wrote it on day 11. Redo it
// from memory in three minutes; if it does not come back, that is the thing to
// fix before starting the real problem, because sortList is nothing but this
// function plus exercise 1 plus recursion.
//
// TIPS
//   ListNode dummy;               a real node on the stack, value 0, next null.
//                                 It is never part of the answer; it exists so
//                                 that "append here" has a place to write to
//                                 even for the very first node.
//   ListNode* tail = &dummy;      the node the next append hangs off
//   tail->next = a;   tail = a;   append the node `a` and move the tail
//   return dummy.next;            the real head. Note the DOT: dummy is an
//                                 object, not a pointer.
//
// When one side runs out, hang the whole remaining other side off the tail in
// one assignment -- there is nothing left to compare it against.
//
// Reuse the nodes you were given. Do not allocate new ones and do not copy
// values around.

#include "check.h"

// Task: merge two lists that are each already sorted ascending.
//   [1, 3] and [2, 4]  ->  [1, 2, 3, 4]
//   [] and [2]         ->  [2]
ListNode* mergeTwo(ListNode* a, ListNode* b) {
    // TODO: dummy head, pick the smaller front each time, then hang the rest
    // >>>
    ListNode dummy;
    ListNode* tail = &dummy;
    while (a != nullptr && b != nullptr) {
        if (a->val <= b->val) {
            tail->next = a;
            a = a->next;
        } else {
            tail->next = b;
            b = b->next;
        }
        tail = tail->next;
    }
    tail->next = (a != nullptr) ? a : b;
    return dummy.next;
    // <<<
    // STUB: return a;
}

int main() {
    ListNode* a1 = buildList({1, 3});
    ListNode* b1 = buildList({2, 4});
    EXPECT_EQ(listToVector(mergeTwo(a1, b1)), vector<int>({1, 2, 3, 4}));

    ListNode* a2 = buildList({1, 2, 4});
    ListNode* b2 = buildList({1, 3, 4});
    EXPECT_EQ(listToVector(mergeTwo(a2, b2)), vector<int>({1, 1, 2, 3, 4, 4}));

    ListNode* a3 = buildList({-5, 0});
    ListNode* b3 = buildList({7});
    EXPECT_EQ(listToVector(mergeTwo(a3, b3)), vector<int>({-5, 0, 7}));

    ListNode* b4 = buildList({2});
    EXPECT_EQ(listToVector(mergeTwo(nullptr, b4)), vector<int>({2}));

    ListNode* a5 = buildList({9});
    EXPECT_EQ(listToVector(mergeTwo(a5, nullptr)), vector<int>({9}));

    EXPECT_EQ(listToVector(mergeTwo(nullptr, nullptr)), vector<int>({}));
    CHECK_REPORT();
}
