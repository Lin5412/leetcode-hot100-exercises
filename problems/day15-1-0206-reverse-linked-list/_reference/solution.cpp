// 206. Reverse Linked List
// https://leetcode.com/problems/reverse-linked-list/
//
// Fill in the method body, run `.\tools\run.ps1 206 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    ListNode* reverseList(ListNode* head) {
        // TODO: exercise 1 is the idea, exercise 2 is the rewiring -- now do it in place
        // >>>
        ListNode* prev = nullptr;
        ListNode* cur = head;
        while (cur != nullptr) {
            ListNode* nxt = cur->next;
            cur->next = prev;
            prev = cur;
            cur = nxt;
        }
        return prev;
        // <<<
        // STUB: return head;
    }
};

int main() {
    Solution s;

    ListNode* a = buildList({1, 2, 3, 4, 5});
    ListNode* ra = s.reverseList(a);
    EXPECT_EQ(listToVector(ra), vector<int>({5, 4, 3, 2, 1}));

    ListNode* b = buildList({1, 2});
    ListNode* rb = s.reverseList(b);
    EXPECT_EQ(listToVector(rb), vector<int>({2, 1}));

    ListNode* c = buildList({7});
    ListNode* rc = s.reverseList(c);
    EXPECT_EQ(listToVector(rc), vector<int>({7}));

    EXPECT_EQ(listToVector(s.reverseList(nullptr)), vector<int>({}));

    freeList(ra);
    freeList(rb);
    freeList(rc);
    CHECK_REPORT();
}
