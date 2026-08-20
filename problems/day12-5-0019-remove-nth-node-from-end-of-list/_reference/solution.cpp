// 19. Remove Nth Node From End of List
// https://leetcode.com/problems/remove-nth-node-from-end-of-list/
//
// Fill in the method body, run `.\tools\run.ps1 19 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        // TODO: exercise 1 says you need the node BEFORE the victim, exercise 2 says a
        // gap of n finds a node from the end. Start the gap at the sentinel and
        // you land on the predecessor in a single pass. n is always valid.
        // >>>
        ListNode dummy(0, head);
        ListNode* fast = &dummy;
        for (int i = 0; i < n; ++i) fast = fast->next;
        ListNode* prev = &dummy;
        while (fast->next != nullptr) {
            fast = fast->next;
            prev = prev->next;
        }
        ListNode* victim = prev->next;
        prev->next = victim->next;
        delete victim;
        return dummy.next;
        // <<<
        // STUB: return head;
    }
};

int main() {
    Solution s;
    ListNode* a = buildList({1, 2, 3, 4, 5});
    EXPECT_EQ(listToVector(s.removeNthFromEnd(a, 2)), vector<int>({1, 2, 3, 5}));

    ListNode* b = buildList({1});
    EXPECT_EQ(listToVector(s.removeNthFromEnd(b, 1)), vector<int>({}));

    ListNode* c = buildList({1, 2});
    EXPECT_EQ(listToVector(s.removeNthFromEnd(c, 1)), vector<int>({1}));

    ListNode* d = buildList({1, 2});
    EXPECT_EQ(listToVector(s.removeNthFromEnd(d, 2)), vector<int>({2}));

    ListNode* e = buildList({1, 2, 3, 4, 5});
    EXPECT_EQ(listToVector(s.removeNthFromEnd(e, 5)), vector<int>({2, 3, 4, 5}));
    CHECK_REPORT();
}
