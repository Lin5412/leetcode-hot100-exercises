// Exercise 24-2  --  walk a list two nodes at a time, from a dummy in front of it
//
// Exercise 1 rewired one pair given the node in front of it. The node in front of
// the FIRST pair does not exist, and that is the second job of the dummy head:
// not to build a list this time, but to give the head a predecessor so the
// first pair is not a special case.
//
//     ListNode dummy;
//     dummy.next = head;          the dummy is glued in front of the real list
//     ListNode* prev = &dummy;
//
// The walk must stop as soon as fewer than two nodes are left, so it needs both
// checks, in this order:
//
//     while (prev->next != nullptr && prev->next->next != nullptr)
//
// && evaluates left to right and stops as soon as one side is false, so the
// second check is never run on a null pointer. Swap the two around and every
// odd length list crashes.
//
// TIPS
//   vector<int> res;
//   res.push_back(prev->next->next->val);   value of the pair's second node
//   prev = prev->next->next;                jump over both nodes of the pair
//   return res;
//
// Nothing is modified here. This exercise is only the loop; exercise 1 was only the
// body. Problem 24 is the two put together.

#include "check.h"

// Task: the value of the second node of every COMPLETE pair, in order.
//   [1, 2, 3, 4, 5] -> [2, 4]      the lone 5 has no partner
//   [1, 2, 3, 4]    -> [2, 4]
//   [1]             -> []
vector<int> secondOfEachPair(ListNode* head) {
    // TODO: dummy in front, then step two nodes per round
    // >>>
    vector<int> res;
    ListNode dummy;
    dummy.next = head;
    ListNode* prev = &dummy;
    while (prev->next != nullptr && prev->next->next != nullptr) {
        res.push_back(prev->next->next->val);
        prev = prev->next->next;
    }
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    ListNode* a = buildList({1, 2, 3, 4, 5});
    ListNode* b = buildList({1, 2, 3, 4});
    ListNode* c = buildList({1});
    ListNode* d = buildList({9, 8, 7, 6, 5, 4});
    EXPECT_EQ(secondOfEachPair(a), vector<int>({2, 4}));
    EXPECT_EQ(secondOfEachPair(b), vector<int>({2, 4}));
    EXPECT_EQ(secondOfEachPair(c), vector<int>({}));
    EXPECT_EQ(secondOfEachPair(nullptr), vector<int>({}));
    EXPECT_EQ(secondOfEachPair(d), vector<int>({8, 6, 4}));
    freeList(a);
    freeList(b);
    freeList(c);
    freeList(d);
    CHECK_REPORT();
}
