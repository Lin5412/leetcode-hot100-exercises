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
        return false;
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
