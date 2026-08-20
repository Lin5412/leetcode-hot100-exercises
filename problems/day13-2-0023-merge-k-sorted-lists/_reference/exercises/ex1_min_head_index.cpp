// Exercise 23-1  --  scan a vector of list heads, empty lists included
//
// The input of problem 23 is a vector<ListNode*>, and two things about it bite.
// An entry can be nullptr -- the problem's own example 3 is lists = [[]], one
// empty list -- so every loop over it needs a null check. And the vector holds
// HEADS, so lists[i]->val is the smallest value still available in list i,
// which makes "the smallest head" the next value of the merged answer.
//
// This exercise is that scan. It is also the core of the other way to solve 23:
// repeatedly take the smallest head, append it, advance that list.
//
// TIPS
//   for (int i = 0; i < (int)lists.size(); ++i) { ... }
//        the cast keeps -Wall quiet: size() is unsigned, i is signed
//   if (lists[i] == nullptr) continue;      skip the empty lists
//   lists[i]->val                            head value of list i
//   int best = -1;                           -1 means "nothing found yet"
//   if (best == -1 || lists[i]->val < lists[best]->val) best = i;
//        || stops at the first true, so lists[best] is never touched while
//        best is still -1
//
// Use `<` and not `<=` so that ties keep the earlier list. Name the loop
// counter `i`, never `count`: with `using namespace std;` that name collides
// with std::count and the compiler error becomes unreadable.

#include "check.h"

// Task: index of the list whose head value is smallest, -1 if every list is
// empty. Ties go to the smaller index.
//   heads 1, 1, 2  ->  0
//   [null, [5], [2]] -> 2
int minHeadIndex(const vector<ListNode*>& lists) {
    // TODO: walk the vector, skip nulls, remember the best index
    // >>>
    int best = -1;
    for (int i = 0; i < (int)lists.size(); ++i) {
        if (lists[i] == nullptr) continue;
        if (best == -1 || lists[i]->val < lists[best]->val) best = i;
    }
    return best;
    // <<<
    // STUB: return -1;
}

int main() {
    vector<ListNode*> v1({buildList({1, 4, 5}), buildList({1, 3, 4}),
                          buildList({2, 6})});
    EXPECT_EQ(minHeadIndex(v1), 0);

    vector<ListNode*> v2({nullptr, buildList({5}), buildList({2})});
    EXPECT_EQ(minHeadIndex(v2), 2);

    vector<ListNode*> v3({buildList({7}), buildList({-3, 100})});
    EXPECT_EQ(minHeadIndex(v3), 1);

    vector<ListNode*> v4({nullptr, nullptr});
    EXPECT_EQ(minHeadIndex(v4), -1);

    vector<ListNode*> v5;
    EXPECT_EQ(minHeadIndex(v5), -1);

    for (ListNode* h : v1) freeList(h);
    for (ListNode* h : v2) freeList(h);
    for (ListNode* h : v3) freeList(h);
    CHECK_REPORT();
}
