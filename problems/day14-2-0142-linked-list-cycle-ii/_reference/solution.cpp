// 142. Linked List Cycle II
// https://leetcode.com/problems/linked-list-cycle-ii/
//
// Fill in the method body, run `.\tools\run.ps1 142 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// Phase 1 is exercise 1: find the node where slow and fast meet.
// Phase 2 is the part you have to take on faith until you read the notes:
// put one pointer back at head, leave the other at the meeting node, then
// advance BOTH by one step at a time. The node where they become equal is the
// first node of the cycle. Why that is true is proved in _reference/notes.md.

#include "check.h"

class Solution {
public:
    ListNode* detectCycle(ListNode* head) {
        // TODO: phase 1 from exercise 1, then the one-step-each walk of phase 2
        // >>>
        ListNode* slow = head;
        ListNode* fast = head;
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
            if (slow == fast) {
                ListNode* p = head;
                while (p != slow) {
                    p = p->next;
                    slow = slow->next;
                }
                return p;
            }
        }
        return nullptr;
        // <<<
        // STUB: return head;
    }
};

// Only used by the assertions below: -1000 stands for "returned nullptr".
int valOf(ListNode* node) { return node == nullptr ? -1000 : node->val; }

int main() {
    Solution s;

    // [3, 2, 0, -4], tail linked back to index 1
    ListNode* a = buildList({3, 2, 0, -4});
    nodeAt(a, 3)->next = nodeAt(a, 1);
    EXPECT_EQ(valOf(s.detectCycle(a)), 2);

    // [1, 2, 3, 4, 5, 6], tail linked back to index 3
    ListNode* b = buildList({1, 2, 3, 4, 5, 6});
    nodeAt(b, 5)->next = nodeAt(b, 3);
    EXPECT_EQ(valOf(s.detectCycle(b)), 4);

    // [1, 2, 3], tail linked back to index 0: the whole list is the cycle
    ListNode* c = buildList({1, 2, 3});
    nodeAt(c, 2)->next = c;
    EXPECT_EQ(valOf(s.detectCycle(c)), 1);

    // a single node pointing at itself
    ListNode* d = buildList({7});
    d->next = d;
    EXPECT_EQ(valOf(s.detectCycle(d)), 7);

    // no cycle
    ListNode* e = buildList({1, 2, 3, 4});
    EXPECT_EQ(valOf(s.detectCycle(e)), -1000);
    EXPECT_EQ(valOf(s.detectCycle(nullptr)), -1000);

    freeList(e);
    CHECK_REPORT();
}
