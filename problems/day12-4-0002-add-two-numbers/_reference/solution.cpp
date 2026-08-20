// 2. Add Two Numbers
// https://leetcode.com/problems/add-two-numbers/
//
// Fill in the method body, run `.\tools\run.ps1 2 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// On LeetCode you must also keep the commented-out struct ListNode at the top of
// their editor as it is; check.h already defines the same type here.

#include "check.h"

class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        // TODO: exercise 3's carry loop, writing into exercise 2's sentinel-built list.
        // The two walks and the carry all live in the same while condition.
        // >>>
        ListNode dummy;
        ListNode* tail = &dummy;
        int carry = 0;
        while (l1 != nullptr || l2 != nullptr || carry != 0) {
            int total = carry;
            if (l1 != nullptr) {
                total += l1->val;
                l1 = l1->next;
            }
            if (l2 != nullptr) {
                total += l2->val;
                l2 = l2->next;
            }
            tail->next = new ListNode(total % 10);
            tail = tail->next;
            carry = total / 10;
        }
        return dummy.next;
        // <<<
        // STUB: return nullptr;
    }
};

int main() {
    Solution s;
    ListNode* a1 = buildList({2, 4, 3});
    ListNode* a2 = buildList({5, 6, 4});
    EXPECT_EQ(listToVector(s.addTwoNumbers(a1, a2)), vector<int>({7, 0, 8}));

    ListNode* b1 = buildList({0});
    ListNode* b2 = buildList({0});
    EXPECT_EQ(listToVector(s.addTwoNumbers(b1, b2)), vector<int>({0}));

    ListNode* c1 = buildList({9, 9, 9, 9, 9, 9, 9});
    ListNode* c2 = buildList({9, 9, 9, 9});
    EXPECT_EQ(listToVector(s.addTwoNumbers(c1, c2)),
              vector<int>({8, 9, 9, 9, 0, 0, 0, 1}));

    ListNode* d1 = buildList({5});
    ListNode* d2 = buildList({5});
    EXPECT_EQ(listToVector(s.addTwoNumbers(d1, d2)), vector<int>({0, 1}));

    ListNode* e1 = buildList({1, 8});
    ListNode* e2 = buildList({0});
    EXPECT_EQ(listToVector(s.addTwoNumbers(e1, e2)), vector<int>({1, 8}));
    CHECK_REPORT();
}
