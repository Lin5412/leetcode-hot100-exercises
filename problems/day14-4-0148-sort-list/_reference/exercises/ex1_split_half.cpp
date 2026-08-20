// Exercise 148-1  --  cut a list into two halves
//
// Merge sort needs the input broken into two independent lists. On an array you
// pass indices around; on a linked list you have to physically cut it, because
// the only way a merge step knows where a half ends is a `next` that is null.
//
// The walk is the same fast/slow pair as everywhere else in the linked-list batch: slow at head,
// fast one node ahead.
//
//     ListNode* slow = head;
//     ListNode* fast = head->next;
//     while (fast != nullptr && fast->next != nullptr) {
//         slow = slow->next;
//         fast = fast->next->next;
//     }
//
// After it, `slow` is the last node of the first half. Two lines finish the job:
// remember `slow->next` as the second head, then set `slow->next = nullptr`.
// The order matters -- cut first and the second head is gone.
//
//   TIPS
//     head == nullptr must be handled before `head->next` is read.
//     A one-node list must come out as [that node] and nullptr, not as two
//     copies of itself: a merge sort whose "half" is the whole input recurses
//     forever.
//
// The function returns the second half; the first half is the caller's original
// `head`, now correctly terminated.

#include "check.h"

// Task: cut the list in two and return the head of the second half.
//   [4, 2, 1, 3]  ->  head becomes [4, 2], returns [1, 3]
//   [1, 2, 3]     ->  head becomes [1, 2], returns [3]
//   [7]           ->  head stays   [7],    returns nullptr
ListNode* splitHalf(ListNode* head) {
    // TODO: fast/slow walk, then remember and cut
    // >>>
    if (head == nullptr) return nullptr;
    ListNode* slow = head;
    ListNode* fast = head->next;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    ListNode* second = slow->next;
    slow->next = nullptr;
    return second;
    // <<<
    // STUB: return nullptr;
}

int main() {
    ListNode* a = buildList({4, 2, 1, 3});
    ListNode* a2 = splitHalf(a);
    EXPECT_EQ(listToVector(a), vector<int>({4, 2}));
    EXPECT_EQ(listToVector(a2), vector<int>({1, 3}));

    ListNode* b = buildList({1, 2, 3});
    ListNode* b2 = splitHalf(b);
    EXPECT_EQ(listToVector(b), vector<int>({1, 2}));
    EXPECT_EQ(listToVector(b2), vector<int>({3}));

    ListNode* c = buildList({5, 4});
    ListNode* c2 = splitHalf(c);
    EXPECT_EQ(listToVector(c), vector<int>({5}));
    EXPECT_EQ(listToVector(c2), vector<int>({4}));

    ListNode* d = buildList({7});
    ListNode* d2 = splitHalf(d);
    EXPECT_EQ(listToVector(d), vector<int>({7}));
    EXPECT_EQ(listToVector(d2), vector<int>({}));

    EXPECT_EQ(listToVector(splitHalf(nullptr)), vector<int>({}));

    freeList(a);
    freeList(a2);
    freeList(b);
    freeList(b2);
    freeList(c);
    freeList(c2);
    freeList(d);
    CHECK_REPORT();
}
