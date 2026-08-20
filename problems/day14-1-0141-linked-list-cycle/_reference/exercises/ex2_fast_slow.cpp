// Exercise 141-2  --  the fast and slow pointer
//
// Two pointers walk the same list from the same start, slow one node per step,
// fast two. On a list with an end, fast falls off after about n/2 steps and
// slow is then standing on the middle node -- which is what this exercise asks
// for. On a list with a cycle fast never falls off, and since it gains exactly
// one node on slow every step, it must eventually land on slow. That is
// problem 141, and it is the same loop.
//
// The loop guard is the whole difficulty:
//
//     while (fast != nullptr && fast->next != nullptr)
//
// fast takes two steps, so both the node it stands on and the node after it
// must exist before it moves. && stops at the first false, so fast->next is
// never read through a null pointer. Write the two checks the other way round
// and every even length list crashes. slow needs no check of its own: it is
// always behind fast, on ground fast has already proved solid.
//
// TIPS
//   ListNode* slow = head;
//   ListNode* fast = head;
//   slow = slow->next;
//   fast = fast->next->next;
//   return slow;
//
// With an even number of nodes this lands on the second of the two middles:
// [1, 2, 3, 4] gives the node holding 3.

#include "check.h"

// Task: the middle node of the list; for an even length, the second middle.
//   [1, 2, 3, 4, 5] -> the node holding 3
//   [1, 2, 3, 4]    -> the node holding 3
//   []              -> nullptr
ListNode* middleNode(ListNode* head) {
    // TODO: slow one step, fast two, guarded so fast never falls through null
    // >>>
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
    // <<<
    // STUB: return nullptr;
}

int main() {
    ListNode* a = buildList({1, 2, 3, 4, 5});
    ListNode* b = buildList({1, 2, 3, 4});
    ListNode* c = buildList({1});
    ListNode* d = buildList({1, 2});
    EXPECT_EQ(listToVector(middleNode(a)), vector<int>({3, 4, 5}));
    EXPECT_EQ(listToVector(middleNode(b)), vector<int>({3, 4}));
    EXPECT_EQ(listToVector(middleNode(c)), vector<int>({1}));
    EXPECT_EQ(listToVector(middleNode(d)), vector<int>({2}));
    EXPECT_EQ(listToVector(middleNode(nullptr)), vector<int>({}));
    freeList(a);
    freeList(b);
    freeList(c);
    freeList(d);
    CHECK_REPORT();
}
