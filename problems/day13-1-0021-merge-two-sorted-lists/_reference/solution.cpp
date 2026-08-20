// 21. Merge Two Sorted Lists
// https://leetcode.com/problems/merge-two-sorted-lists/
//
// Fill in the method body, run `.\tools\run.ps1 21 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// This is exercise 2 with one change: instead of taking one node from each list in
// turn, take the node with the smaller value.

#include "check.h"

class Solution {
public:
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        // TODO: dummy + tail from exercise 1, splice and remainder from exercise 2
        // >>>
        ListNode dummy;
        ListNode* tail = &dummy;
        while (list1 != nullptr && list2 != nullptr) {
            if (list1->val <= list2->val) {
                tail->next = list1;
                list1 = list1->next;
            } else {
                tail->next = list2;
                list2 = list2->next;
            }
            tail = tail->next;
        }
        tail->next = (list1 != nullptr) ? list1 : list2;
        return dummy.next;
        // <<<
        // STUB: return nullptr;
    }
};

int main() {
    Solution s;

    ListNode* a1 = buildList({1, 2, 4});
    ListNode* b1 = buildList({1, 3, 4});
    EXPECT_EQ(listToVector(s.mergeTwoLists(a1, b1)),
              vector<int>({1, 1, 2, 3, 4, 4}));

    EXPECT_EQ(listToVector(s.mergeTwoLists(nullptr, nullptr)), vector<int>({}));

    ListNode* b2 = buildList({0});
    EXPECT_EQ(listToVector(s.mergeTwoLists(nullptr, b2)), vector<int>({0}));

    ListNode* a3 = buildList({5});
    ListNode* b3 = buildList({1, 2, 3});
    EXPECT_EQ(listToVector(s.mergeTwoLists(a3, b3)), vector<int>({1, 2, 3, 5}));

    ListNode* a4 = buildList({-100, 0, 100});
    ListNode* b4 = buildList({-100, -100});
    EXPECT_EQ(listToVector(s.mergeTwoLists(a4, b4)),
              vector<int>({-100, -100, -100, 0, 100}));

    CHECK_REPORT();
}
