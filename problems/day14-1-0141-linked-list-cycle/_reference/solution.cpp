// 141. Linked List Cycle
// https://leetcode.com/problems/linked-list-cycle/
//
// Fill in the method body, run `.\tools\run.ps1 141 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// Exercise 2's loop with one line added inside it: after both pointers have moved,
// check whether they are standing on the same node. Compare the POINTERS
// (slow == fast), never the values -- two different nodes can hold the same
// value.
//
// The main below builds the cycles the way exercise 1 did, by hand.

#include "check.h"

class Solution {
public:
    bool hasCycle(ListNode* head) {
        // TODO: fast and slow; they meet if and only if there is a cycle
        // >>>
        ListNode* slow = head;
        ListNode* fast = head;
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
            if (slow == fast) return true;
        }
        return false;
        // <<<
        // STUB: return false;
    }
};

int main() {
    Solution s;

    ListNode* a = buildList({3, 2, 0, -4});
    nodeAt(a, 3)->next = nodeAt(a, 1);
    EXPECT_TRUE(s.hasCycle(a));

    ListNode* b = buildList({1, 2});
    nodeAt(b, 1)->next = nodeAt(b, 0);
    EXPECT_TRUE(s.hasCycle(b));

    ListNode* c = buildList({1});
    c->next = c;
    EXPECT_TRUE(s.hasCycle(c));

    ListNode* d = buildList({1});
    EXPECT_FALSE(s.hasCycle(d));

    ListNode* e = buildList({1, 2, 3, 4, 5});
    EXPECT_FALSE(s.hasCycle(e));

    EXPECT_FALSE(s.hasCycle(nullptr));

    // a long list whose tail points at its own middle
    ListNode* f = buildList({1, 2, 3, 4, 5, 6, 7, 8, 9});
    nodeAt(f, 8)->next = nodeAt(f, 4);
    EXPECT_TRUE(s.hasCycle(f));

    freeList(d);
    freeList(e);
    CHECK_REPORT();
}
