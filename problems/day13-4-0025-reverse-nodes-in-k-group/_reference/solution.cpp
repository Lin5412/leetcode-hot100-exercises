// 25. Reverse Nodes in k-Group
// https://leetcode.com/problems/reverse-nodes-in-k-group/
//
// Fill in the method body, run `.\tools\run.ps1 25 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode. Keep the
// two private helpers: LeetCode accepts helper members of the class.
//
// hasAtLeast is exercise 2 and reverseFirstK is exercise 3, both already filled in.
// What is left is the stitching: walk block by block, and for each block that
// is complete, hang the reversed block where the block used to be.
//
// The only state you need is a pointer to the node in FRONT of the current
// block. Call it prevTail. It starts at the dummy, and after reversing a block
// it becomes that block's tail -- which, as exercise 3 showed, is the node that was
// the block's head before the reversal.

#include "check.h"

class Solution {
public:
    ListNode* reverseKGroup(ListNode* head, int k) {
        // TODO: dummy in front, loop while a full block is ahead, relink
        // >>>
        ListNode dummy;
        dummy.next = head;
        ListNode* prevTail = &dummy;
        while (hasAtLeast(prevTail->next, k)) {
            ListNode* blockTail = prevTail->next;
            prevTail->next = reverseFirstK(blockTail, k);
            prevTail = blockTail;
        }
        return dummy.next;
        // <<<
        // STUB: return head;
    }

private:
    bool hasAtLeast(ListNode* node, int k) {
        for (int i = 0; i < k; ++i) {
            if (node == nullptr) return false;
            node = node->next;
        }
        return true;
    }

    ListNode* reverseFirstK(ListNode* node, int k) {
        ListNode* prev = nullptr;
        ListNode* cur = node;
        for (int i = 0; i < k; ++i) {
            ListNode* nxt = cur->next;
            cur->next = prev;
            prev = cur;
            cur = nxt;
        }
        node->next = cur;
        return prev;
    }
};

int main() {
    Solution s;

    ListNode* a = buildList({1, 2, 3, 4, 5});
    EXPECT_EQ(listToVector(s.reverseKGroup(a, 2)), vector<int>({2, 1, 4, 3, 5}));

    ListNode* b = buildList({1, 2, 3, 4, 5});
    EXPECT_EQ(listToVector(s.reverseKGroup(b, 3)), vector<int>({3, 2, 1, 4, 5}));

    ListNode* c = buildList({1, 2, 3, 4, 5});
    EXPECT_EQ(listToVector(s.reverseKGroup(c, 1)), vector<int>({1, 2, 3, 4, 5}));

    ListNode* d = buildList({1, 2, 3, 4, 5, 6});
    EXPECT_EQ(listToVector(s.reverseKGroup(d, 3)), vector<int>({3, 2, 1, 6, 5, 4}));

    ListNode* e = buildList({1});
    EXPECT_EQ(listToVector(s.reverseKGroup(e, 1)), vector<int>({1}));

    ListNode* f = buildList({1, 2, 3, 4});
    EXPECT_EQ(listToVector(s.reverseKGroup(f, 4)), vector<int>({4, 3, 2, 1}));

    CHECK_REPORT();
}
