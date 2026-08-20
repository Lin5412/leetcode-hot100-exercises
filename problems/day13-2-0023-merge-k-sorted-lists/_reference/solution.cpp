// 23. Merge k Sorted Lists
// https://leetcode.com/problems/merge-k-sorted-lists/
//
// Fill in the method body, run `.\tools\run.ps1 23 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode. Keep the
// private mergeTwo: LeetCode accepts helper members of the class.
//
// mergeTwo is your problem 21 answer, already filled in. What is left is exercise
// 2's round, repeated until a single list remains.

#include "check.h"

class Solution {
public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        // TODO: guard the empty input, then run exercise 2's round in a loop
        // >>>
        if (lists.empty()) return nullptr;
        vector<ListNode*> cur = lists;
        while (cur.size() > 1) {
            vector<ListNode*> nextRound;
            for (size_t i = 0; i < cur.size(); i += 2) {
                if (i + 1 < cur.size()) {
                    nextRound.push_back(mergeTwo(cur[i], cur[i + 1]));
                } else {
                    nextRound.push_back(cur[i]);
                }
            }
            cur = nextRound;
        }
        return cur[0];
        // <<<
        // STUB: return nullptr;
    }

private:
    ListNode* mergeTwo(ListNode* a, ListNode* b) {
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
    }
};

int main() {
    Solution s;

    vector<ListNode*> lists1({buildList({1, 4, 5}), buildList({1, 3, 4}),
                              buildList({2, 6})});
    EXPECT_EQ(listToVector(s.mergeKLists(lists1)),
              vector<int>({1, 1, 2, 3, 4, 4, 5, 6}));

    vector<ListNode*> lists2;
    EXPECT_EQ(listToVector(s.mergeKLists(lists2)), vector<int>({}));

    vector<ListNode*> lists3({nullptr});
    EXPECT_EQ(listToVector(s.mergeKLists(lists3)), vector<int>({}));

    vector<ListNode*> lists4({buildList({-2, -1}), nullptr, buildList({0}),
                              buildList({-3})});
    EXPECT_EQ(listToVector(s.mergeKLists(lists4)),
              vector<int>({-3, -2, -1, 0}));

    vector<ListNode*> lists5({buildList({1, 2, 3, 4, 5})});
    EXPECT_EQ(listToVector(s.mergeKLists(lists5)),
              vector<int>({1, 2, 3, 4, 5}));

    vector<ListNode*> lists6({buildList({5}), buildList({4}), buildList({3}),
                              buildList({2}), buildList({1})});
    EXPECT_EQ(listToVector(s.mergeKLists(lists6)),
              vector<int>({1, 2, 3, 4, 5}));

    CHECK_REPORT();
}
