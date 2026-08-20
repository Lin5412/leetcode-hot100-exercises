// Exercise 234-1  --  where does the second half of a list start?
//
// You already used the fast/slow pair to answer "is there a cycle". The same
// pair answers "where is the middle", because when the fast pointer falls off
// the end the slow pointer has walked exactly half as far.
//
// Today's convention, used by every problem of this day: start slow at head and
// fast ONE NODE AHEAD of it.
//
//     ListNode* slow = head;
//     ListNode* fast = head->next;
//     while (fast != nullptr && fast->next != nullptr) {
//         slow = slow->next;
//         fast = fast->next->next;
//     }
//
// When that loop ends, `slow` is the LAST node of the first half, so the second
// half starts at `slow->next`. On an odd-length list the extra middle node is
// left in the first half:
//
//     1 2 3 4     ->  first half 1 2      second half 3 4
//     1 2 3 4 5   ->  first half 1 2 3    second half 4 5
//
// TIPS
//   head == nullptr must be handled BEFORE `head->next` is read; dereferencing
//   a null pointer is not an error you get told about, it is a crash.
//   `slow->next` is safe as soon as head is non-null, since slow is a real node.

#include "check.h"

// Task: return the first node of the second half, under the split above.
//   [1, 2, 3, 4]    -> the node holding 3
//   [1, 2, 3, 4, 5] -> the node holding 4
//   [9]             -> nullptr   (the whole list is the first half)
//   nullptr         -> nullptr
ListNode* secondHalf(ListNode* head) {
    // TODO: guard the empty list, run the fast/slow walk, return slow->next
    // >>>
    if (head == nullptr) return nullptr;
    ListNode* slow = head;
    ListNode* fast = head->next;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow->next;
    // <<<
    // STUB: return head;
}

int main() {
    ListNode* a = buildList({1, 2, 3, 4});
    EXPECT_EQ(listToVector(secondHalf(a)), vector<int>({3, 4}));

    ListNode* b = buildList({1, 2, 3, 4, 5});
    EXPECT_EQ(listToVector(secondHalf(b)), vector<int>({4, 5}));

    ListNode* c = buildList({1, 2});
    EXPECT_EQ(listToVector(secondHalf(c)), vector<int>({2}));

    ListNode* d = buildList({9});
    EXPECT_EQ(listToVector(secondHalf(d)), vector<int>({}));

    EXPECT_EQ(listToVector(secondHalf(nullptr)), vector<int>({}));

    freeList(a);
    freeList(b);
    freeList(c);
    freeList(d);
    CHECK_REPORT();
}
