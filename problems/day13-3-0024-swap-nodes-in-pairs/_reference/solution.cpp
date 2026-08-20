// 24. Swap Nodes in Pairs
// https://leetcode.com/problems/swap-nodes-in-pairs/
//
// Fill in the method body, run `.\tools\run.ps1 24 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// Exercise 2's loop with exercise 1's body inside it. One thing to get right: after a
// swap, the node that should become the next `prev` is the one that moved to
// the second position, not prev->next->next.

#include "check.h"

class Solution {
public:
    ListNode* swapPairs(ListNode* head) {
        // TODO: dummy in front, walk two at a time, rewire each pair
        // >>>
        ListNode dummy;
        dummy.next = head;
        ListNode* prev = &dummy;
        while (prev->next != nullptr && prev->next->next != nullptr) {
            ListNode* a = prev->next;
            ListNode* b = a->next;
            a->next = b->next;
            b->next = a;
            prev->next = b;
            prev = a;
        }
        return dummy.next;
        // <<<
        // STUB: return nullptr;
    }
};

int main() {
    Solution s;

    ListNode* a = buildList({1, 2, 3, 4});
    EXPECT_EQ(listToVector(s.swapPairs(a)), vector<int>({2, 1, 4, 3}));

    EXPECT_EQ(listToVector(s.swapPairs(nullptr)), vector<int>({}));

    ListNode* c = buildList({1});
    EXPECT_EQ(listToVector(s.swapPairs(c)), vector<int>({1}));

    ListNode* d = buildList({1, 2, 3});
    EXPECT_EQ(listToVector(s.swapPairs(d)), vector<int>({2, 1, 3}));

    ListNode* e = buildList({1, 2, 3, 4, 5, 6, 7});
    EXPECT_EQ(listToVector(s.swapPairs(e)), vector<int>({2, 1, 4, 3, 6, 5, 7}));

    CHECK_REPORT();
}
