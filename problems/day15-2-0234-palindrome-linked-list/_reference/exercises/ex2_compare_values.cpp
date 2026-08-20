// Exercise 234-2  --  walk two lists side by side and compare values
//
// The palindrome check ends with two lists in hand: the first half, and the
// reversed second half. They are compared value by value. On an odd-length list
// the first half is one node longer, and that extra node is the middle element,
// which never needs checking. So the rule is: compare while BOTH lists still
// have a node, and stop when the shorter one runs out.
//
// TIPS
//   while (a != nullptr && b != nullptr) { ... }
//                                 stops as soon as either side is exhausted
//   a->val != b->val              values differ -> the answer is already false
//   a = a->next;   b = b->next;   advance both, every iteration
//
// Polarity, because this is where boolean functions usually go wrong: return
// `false` from INSIDE the loop, the moment a pair differs, and return `true`
// only after the loop has finished. If your result comes out inverted on every
// single case, you wrote the two the other way round.

#include "check.h"

// Task: do the two lists agree on every position where both still have a node?
//   [1, 2, 3] vs [1, 2, 3]    -> true
//   [1, 2, 3] vs [1, 2]       -> true   (the shorter one ran out, no mismatch)
//   [1, 2, 3] vs [1, 9, 3]    -> false
//   anything  vs nullptr      -> true   (nothing to compare)
bool sameValues(ListNode* a, ListNode* b) {
    // TODO: the loop above
    // >>>
    while (a != nullptr && b != nullptr) {
        if (a->val != b->val) return false;
        a = a->next;
        b = b->next;
    }
    return true;
    // <<<
    // STUB: return false;
}

int main() {
    ListNode* a = buildList({1, 2, 3});
    ListNode* b = buildList({1, 2, 3});
    ListNode* c = buildList({1, 2});
    ListNode* d = buildList({1, 9, 3});
    ListNode* e = buildList({9, 2, 3});
    ListNode* f = buildList({1, 2, 9});

    EXPECT_TRUE(sameValues(a, b));
    EXPECT_TRUE(sameValues(a, c));
    EXPECT_TRUE(sameValues(c, a));
    EXPECT_FALSE(sameValues(a, d));
    EXPECT_FALSE(sameValues(a, e));
    EXPECT_FALSE(sameValues(a, f));
    EXPECT_TRUE(sameValues(a, nullptr));
    EXPECT_TRUE(sameValues(nullptr, nullptr));

    freeList(a);
    freeList(b);
    freeList(c);
    freeList(d);
    freeList(e);
    freeList(f);
    CHECK_REPORT();
}
