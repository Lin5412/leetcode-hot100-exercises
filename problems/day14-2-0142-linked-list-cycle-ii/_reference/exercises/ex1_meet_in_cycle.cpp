// Exercise 142-1  --  from "is there a cycle" to "where did they meet"
//
// #141 only needed a yes/no answer, so the fast/slow walk could stop the moment
// the two pointers coincided. Here the node they coincided ON is the piece of
// information the real solution is built from, so return it instead of `true`.
//
// The walk itself is unchanged: slow moves one node, fast moves two, both start
// at head. Two details decide whether it works:
//
//   * Advance FIRST, compare AFTER. If you test `slow == fast` before the first
//     step, they are both still `head` and you return head for every input.
//   * The guard is `while (fast != nullptr && fast->next != nullptr)`. Fast is
//     about to read `fast->next->next`, so both of those have to exist. Falling
//     out of that loop is exactly what "no cycle" means.
//
// TIPS
//   slow == fast                  compares ADDRESSES, not values. Two different
//                                 nodes holding 2 are not equal.
//   return nullptr;               the answer when the loop ends normally
//
// valOf below is written for you; the assertions print a value instead of an
// address, and -1000 stands for "returned nullptr".

#include "check.h"

int valOf(ListNode* node) { return node == nullptr ? -1000 : node->val; }

// Task: run the fast/slow walk and return the node where they meet, or nullptr
// if the list has no cycle.
ListNode* meetingNode(ListNode* head) {
    // TODO: advance slow by one and fast by two, compare after each step
    // >>>
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return slow;
    }
    return nullptr;
    // <<<
    // STUB: return head;
}

int main() {
    // [3, 2, 0, -4] with the tail linked back to index 1
    ListNode* a = buildList({3, 2, 0, -4});
    nodeAt(a, 3)->next = nodeAt(a, 1);
    EXPECT_EQ(valOf(meetingNode(a)), -4);

    // [1, 2, 3] with the tail linked back to index 1
    ListNode* b = buildList({1, 2, 3});
    nodeAt(b, 2)->next = nodeAt(b, 1);
    EXPECT_EQ(valOf(meetingNode(b)), 3);

    // [1, 2, 3, 4, 5, 6] with the tail linked back to index 3
    ListNode* e = buildList({1, 2, 3, 4, 5, 6});
    nodeAt(e, 5)->next = nodeAt(e, 3);
    EXPECT_EQ(valOf(meetingNode(e)), 4);

    // a single node pointing at itself
    ListNode* c = buildList({7});
    c->next = c;
    EXPECT_EQ(valOf(meetingNode(c)), 7);

    // no cycle at all
    ListNode* d = buildList({1, 2, 3});
    EXPECT_EQ(valOf(meetingNode(d)), -1000);
    EXPECT_EQ(valOf(meetingNode(nullptr)), -1000);

    freeList(d);
    CHECK_REPORT();
}
