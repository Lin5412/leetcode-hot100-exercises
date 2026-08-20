// Exercise 25-2  --  are there at least k nodes left?
//
// Problem 25 reverses the list in blocks of k and must leave a trailing block
// of fewer than k nodes alone, so before touching anything it has to know
// whether a full block is still ahead. A linked list cannot answer that in
// O(1): you walk, and you may stop after k steps because the answer is decided
// by then.
//
// TIPS
//   for (int i = 0; i < k; ++i) {
//       if (head == nullptr) return false;
//       head = head->next;
//   }
//   return true;
//
// `head` is a copy of the caller's pointer. Moving it inside this function does
// not move theirs, so walking it is free -- but a pointer copy is the only
// thing that is free: head->next = ... would change their real list.
//
// Name the loop counter `i`. `count` collides with std::count under
// `using namespace std;` and turns a two word error into a page of template
// noise.

#include "check.h"

// Task: true when the list has k or more nodes.
//   [1, 2, 3], k = 3 -> true
//   [1, 2, 3], k = 4 -> false
//   any list,  k = 0 -> true
bool hasAtLeast(ListNode* head, int k) {
    // TODO: at most k steps, report whether they all existed
    // >>>
    for (int i = 0; i < k; ++i) {
        if (head == nullptr) return false;
        head = head->next;
    }
    return true;
    // <<<
    // STUB: return false;
}

int main() {
    ListNode* a = buildList({1, 2, 3});
    EXPECT_TRUE(hasAtLeast(a, 3));
    EXPECT_TRUE(hasAtLeast(a, 1));
    EXPECT_TRUE(hasAtLeast(a, 0));
    EXPECT_FALSE(hasAtLeast(a, 4));
    EXPECT_FALSE(hasAtLeast(a, 100));
    EXPECT_FALSE(hasAtLeast(nullptr, 1));
    EXPECT_TRUE(hasAtLeast(nullptr, 0));
    // the walk must not consume the list
    EXPECT_EQ(listToVector(a), vector<int>({1, 2, 3}));
    freeList(a);
    CHECK_REPORT();
}
