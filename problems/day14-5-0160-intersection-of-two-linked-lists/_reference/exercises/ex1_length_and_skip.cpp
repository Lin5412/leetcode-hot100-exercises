// Exercise 160-1  --  the two primitives that align two lists
//
// Two lists that share a tail can have different lengths, so walking them side
// by side from their heads compares the wrong pairs. The fix is to measure both
// and drop the extra nodes off the front of the longer one first. That needs
// exactly two helpers, and this exercise is both of them.
//
// TIPS
//   int n = 0;
//   for (ListNode* p = head; p != nullptr; p = p->next) ++n;
//                                 counting walk. Do NOT name the counter
//                                 `count` -- with `using namespace std;` that
//                                 collides with std::count and the error you
//                                 get back mentions overload resolution, not
//                                 the missing type.
//   while (k > 0 && head != nullptr) { head = head->next; --k; }
//                                 `head` is your own copy of the pointer, so
//                                 reassigning it is free and the caller's
//                                 pointer is untouched.
//
// Name the second one `skipNodes`, not `advance` or `forward`: both of those
// already exist in namespace std and would make the call ambiguous.

#include "check.h"

// Task 1: how many nodes does the list have?
//   [1, 2, 3, 4, 5] -> 5
//   nullptr         -> 0
int listLength(ListNode* head) {
    // TODO: a counting walk
    // >>>
    int n = 0;
    for (ListNode* p = head; p != nullptr; p = p->next) ++n;
    return n;
    // <<<
    // STUB: return -1;
}

// Task 2: move k nodes forward and return where you land. Walking past the end
// gives nullptr rather than a crash.
//   skipNodes([1, 2, 3, 4, 5], 2) -> the node holding 3
//   skipNodes([1, 2, 3, 4, 5], 0) -> the node holding 1
//   skipNodes([1, 2, 3, 4, 5], 9) -> nullptr
ListNode* skipNodes(ListNode* head, int k) {
    // TODO: step forward k times, stopping early if the list runs out
    // >>>
    while (k > 0 && head != nullptr) {
        head = head->next;
        --k;
    }
    return head;
    // <<<
    // STUB: return head;
}

int main() {
    ListNode* a = buildList({1, 2, 3, 4, 5});
    ListNode* b = buildList({8});

    EXPECT_EQ(listLength(a), 5);
    EXPECT_EQ(listLength(b), 1);
    EXPECT_EQ(listLength(nullptr), 0);

    EXPECT_EQ(listToVector(skipNodes(a, 2)), vector<int>({3, 4, 5}));
    EXPECT_EQ(listToVector(skipNodes(a, 0)), vector<int>({1, 2, 3, 4, 5}));
    EXPECT_EQ(listToVector(skipNodes(a, 5)), vector<int>({}));
    EXPECT_EQ(listToVector(skipNodes(a, 9)), vector<int>({}));
    EXPECT_EQ(listToVector(skipNodes(nullptr, 3)), vector<int>({}));

    freeList(a);
    freeList(b);
    CHECK_REPORT();
}
