// Exercise 23-2  --  one round of pairwise merging
//
// mergeTwo below is the function you wrote for problem 21, handed to you so
// that this exercise is only about the bookkeeping around it.
//
// One round turns [A, B, C, D, E] into [merge(A,B), merge(C,D), E]: walk the
// vector two entries at a time, merge a pair when there is one, and carry a
// lone last entry over untouched. Each round roughly halves the number of
// lists, so after about log2(k) rounds a single list is left -- and that is the
// whole of problem 23.
//
// TIPS
//   vector<ListNode*> res;
//   for (size_t i = 0; i < lists.size(); i += 2) { ... }
//        i += 2 steps by two; size_t is the type of size(), so -Wall stays quiet
//   if (i + 1 < lists.size()) { ... } else { ... }
//        the guard for the odd last entry
//   res.push_back(mergeTwo(lists[i], lists[i + 1]));
//   res.push_back(lists[i]);
//
// mergeTwo(A, nullptr) returns A, so a null entry needs no special case here.

#include "check.h"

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

vector<vector<int>> valuesOf(const vector<ListNode*>& lists) {
    vector<vector<int>> res;
    for (ListNode* h : lists) res.push_back(listToVector(h));
    return res;
}

// Task: merge entry 0 with 1, entry 2 with 3, and so on; an entry without a
// partner moves over as it is.
//   [[1,4,5], [1,3,4], [2,6]]  ->  [[1,1,3,4,4,5], [2,6]]
vector<ListNode*> oneRound(const vector<ListNode*>& lists) {
    // TODO: step through the vector two at a time
    // >>>
    vector<ListNode*> res;
    for (size_t i = 0; i < lists.size(); i += 2) {
        if (i + 1 < lists.size()) {
            res.push_back(mergeTwo(lists[i], lists[i + 1]));
        } else {
            res.push_back(lists[i]);
        }
    }
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    vector<ListNode*> v1({buildList({1, 4, 5}), buildList({1, 3, 4}),
                          buildList({2, 6})});
    EXPECT_EQ(valuesOf(oneRound(v1)),
              vector<vector<int>>({{1, 1, 3, 4, 4, 5}, {2, 6}}));

    vector<ListNode*> v2({buildList({1}), buildList({2}), buildList({3}),
                          buildList({0})});
    EXPECT_EQ(valuesOf(oneRound(v2)), vector<vector<int>>({{1, 2}, {0, 3}}));

    vector<ListNode*> v3({nullptr, buildList({9})});
    EXPECT_EQ(valuesOf(oneRound(v3)), vector<vector<int>>({{9}}));

    vector<ListNode*> v4({buildList({4, 8})});
    EXPECT_EQ(valuesOf(oneRound(v4)), vector<vector<int>>({{4, 8}}));

    vector<ListNode*> v5;
    EXPECT_EQ(valuesOf(oneRound(v5)), vector<vector<int>>({}));
    CHECK_REPORT();
}
