// 148. Sort List
// https://leetcode.com/problems/sort-list/
//
// Fill in the THREE bodies below, run `.\tools\run.ps1 148 solution`, then
// paste the whole `class Solution { ... };` (the private helpers included, not
// the main below) into LeetCode.
//
// sortList is merge sort spelled out on a list: a list of zero or one node is
// already sorted, anything longer gets cut in half, both halves get sorted by
// the same function, and the two sorted halves get merged. The two helpers are
// exercise 1 and exercise 2 verbatim.

#include "check.h"

class Solution {
public:
    ListNode* sortList(ListNode* head) {
        // TODO: base case, split, recurse on both halves, merge the results
        // >>>
        if (head == nullptr || head->next == nullptr) return head;
        ListNode* second = splitHalf(head);
        ListNode* left = sortList(head);
        ListNode* right = sortList(second);
        return mergeTwo(left, right);
        // <<<
        // STUB: return head;
    }

private:
    ListNode* splitHalf(ListNode* head) {
        // TODO: exercise 1
        // >>>
        if (head == nullptr) return nullptr;
        ListNode* slow = head;
        ListNode* fast = head->next;
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }
        ListNode* second = slow->next;
        slow->next = nullptr;
        return second;
        // <<<
        // STUB: return nullptr;
    }

    ListNode* mergeTwo(ListNode* a, ListNode* b) {
        // TODO: exercise 2
        // >>>
        ListNode dummy;
        ListNode* tail = &dummy;
        while (a != nullptr && b != nullptr) {
            if (a->val <= b->val) {
                tail->next = a;
                a = a->next;
            } else {
                tail->next = b;
                b = b->next;
            }
            tail = tail->next;
        }
        tail->next = (a != nullptr) ? a : b;
        return dummy.next;
        // <<<
        // STUB: return a;
    }
};

int main() {
    Solution s;

    ListNode* a = buildList({4, 2, 1, 3});
    ListNode* ra = s.sortList(a);
    EXPECT_EQ(listToVector(ra), vector<int>({1, 2, 3, 4}));

    ListNode* b = buildList({-1, 5, 3, 4, 0});
    ListNode* rb = s.sortList(b);
    EXPECT_EQ(listToVector(rb), vector<int>({-1, 0, 3, 4, 5}));

    ListNode* c = buildList({2, 1});
    ListNode* rc = s.sortList(c);
    EXPECT_EQ(listToVector(rc), vector<int>({1, 2}));

    ListNode* d = buildList({3, 3, 1, 3, 1});
    ListNode* rd = s.sortList(d);
    EXPECT_EQ(listToVector(rd), vector<int>({1, 1, 3, 3, 3}));

    ListNode* e = buildList({8});
    ListNode* re = s.sortList(e);
    EXPECT_EQ(listToVector(re), vector<int>({8}));

    EXPECT_EQ(listToVector(s.sortList(nullptr)), vector<int>({}));

    ListNode* f = buildList({9, 8, 7, 6, 5, 4, 3, 2, 1});
    ListNode* rf = s.sortList(f);
    EXPECT_EQ(listToVector(rf), vector<int>({1, 2, 3, 4, 5, 6, 7, 8, 9}));

    freeList(ra);
    freeList(rb);
    freeList(rc);
    freeList(rd);
    freeList(re);
    freeList(rf);
    CHECK_REPORT();
}
