// 234. Palindrome Linked List
// https://leetcode.com/problems/palindrome-linked-list/
//
// Fill in the method body, run `.\tools\run.ps1 234 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    bool isPalindrome(ListNode* head) {
        // TODO: exercise 1 finds the split, #206 reverses the tail, exercise 2 compares
        // >>>
        if (head == nullptr) return true;
        ListNode* slow = head;
        ListNode* fast = head->next;
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }
        ListNode* second = slow->next;
        slow->next = nullptr;

        ListNode* prev = nullptr;
        while (second != nullptr) {
            ListNode* nxt = second->next;
            second->next = prev;
            prev = second;
            second = nxt;
        }

        ListNode* p = head;
        ListNode* q = prev;
        while (p != nullptr && q != nullptr) {
            if (p->val != q->val) return false;
            p = p->next;
            q = q->next;
        }
        return true;
        // <<<
        // STUB: return false;
    }
};

int main() {
    Solution s;

    ListNode* a = buildList({1, 2, 2, 1});
    EXPECT_TRUE(s.isPalindrome(a));

    ListNode* b = buildList({1, 2, 3, 2, 1});
    EXPECT_TRUE(s.isPalindrome(b));

    ListNode* c = buildList({1, 2});
    EXPECT_FALSE(s.isPalindrome(c));

    ListNode* d = buildList({1, 2, 3, 4, 1});
    EXPECT_FALSE(s.isPalindrome(d));

    ListNode* e = buildList({5});
    EXPECT_TRUE(s.isPalindrome(e));

    ListNode* f = buildList({1, 0, 1});
    EXPECT_TRUE(s.isPalindrome(f));

    ListNode* g = buildList({1, 1, 2, 1});
    EXPECT_FALSE(s.isPalindrome(g));

    CHECK_REPORT();
}
