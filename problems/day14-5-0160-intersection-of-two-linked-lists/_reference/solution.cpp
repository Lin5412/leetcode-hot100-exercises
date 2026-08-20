// 160. Intersection of Two Linked Lists
// https://leetcode.com/problems/intersection-of-two-linked-lists/
//
// Fill in the method body, run `.\tools\run.ps1 160 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// Measure both lists, drop the length difference off the front of the longer
// one, then walk the two in lockstep until the POINTERS are equal. If they
// never intersect both reach nullptr at the same time, and nullptr is exactly
// the answer you have to return.

#include "check.h"

class Solution {
public:
    ListNode* getIntersectionNode(ListNode* headA, ListNode* headB) {
        // TODO: exercise 1 gives you the two primitives, exercise 2 gives you `==`
        // >>>
        int lenA = 0;
        for (ListNode* p = headA; p != nullptr; p = p->next) ++lenA;
        int lenB = 0;
        for (ListNode* p = headB; p != nullptr; p = p->next) ++lenB;

        ListNode* pa = headA;
        ListNode* pb = headB;
        while (lenA > lenB) {
            pa = pa->next;
            --lenA;
        }
        while (lenB > lenA) {
            pb = pb->next;
            --lenB;
        }
        while (pa != pb) {
            pa = pa->next;
            pb = pb->next;
        }
        return pa;
        // <<<
        // STUB: return headA;
    }
};

// Only used by the assertions below: -1000 stands for "returned nullptr".
int valOf(ListNode* node) { return node == nullptr ? -1000 : node->val; }

int main() {
    Solution s;

    // listA = [4, 1, 8, 4, 5], listB = [5, 6, 1, 8, 4, 5], meeting at 8
    ListNode* shared1 = buildList({8, 4, 5});
    ListNode* a1 = buildList({4, 1});
    nodeAt(a1, 1)->next = shared1;
    ListNode* b1 = buildList({5, 6, 1});
    nodeAt(b1, 2)->next = shared1;
    EXPECT_EQ(valOf(s.getIntersectionNode(a1, b1)), 8);
    EXPECT_EQ(valOf(s.getIntersectionNode(b1, a1)), 8);

    // listA = [1, 9, 1, 2, 4], listB = [3, 2, 4], meeting at 2
    ListNode* shared2 = buildList({2, 4});
    ListNode* a2 = buildList({1, 9, 1});
    nodeAt(a2, 2)->next = shared2;
    ListNode* b2 = buildList({3});
    b2->next = shared2;
    EXPECT_EQ(valOf(s.getIntersectionNode(a2, b2)), 2);

    // the whole of B is the shared part
    ListNode* a3 = buildList({7, 7});
    nodeAt(a3, 1)->next = shared2;
    EXPECT_EQ(valOf(s.getIntersectionNode(a3, shared2)), 2);

    // no intersection: [2, 6, 4] and [1, 5]
    ListNode* a4 = buildList({2, 6, 4});
    ListNode* b4 = buildList({1, 5});
    EXPECT_EQ(valOf(s.getIntersectionNode(a4, b4)), -1000);

    // equal values, different nodes
    ListNode* a5 = buildList({1, 2});
    ListNode* b5 = buildList({1, 2});
    EXPECT_EQ(valOf(s.getIntersectionNode(a5, b5)), -1000);

    CHECK_REPORT();
}
