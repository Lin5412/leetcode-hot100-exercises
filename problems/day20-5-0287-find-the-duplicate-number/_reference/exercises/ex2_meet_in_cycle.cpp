// Exercise 287-2  --  Floyd phase 1: get the two pointers onto the cycle
//
// Same machine you used on #142 Linked List Cycle II, with `p = p->next` replaced
// by `p = nums[p]`. slow takes one arrow per round, fast takes two:
//
//     slow = nums[slow];
//     fast = nums[nums[fast]];
//
// Both start at index 0, but they must each move once BEFORE the first comparison,
// otherwise the loop sees slow == fast == 0 immediately and stops on the spot.
// The usual way to arrange that is to initialise them already one and two steps in.
//
// fast is inside the cycle after at most n steps and never leaves it, and it gains
// one position per round on slow, so it catches slow within one lap. There is no
// null check to write: the walk cannot run off the end of the array.
//
// The node they meet at is somewhere ON the cycle, but generally NOT its entrance.
// Which node it is depends on how you set the two pointers up, so this exercise only
// checks that whatever you return really lies on the cycle. Turning that meeting
// point into the entrance is exercise 3.
//
// TIPS
//   int slow = nums[0];              one step in
//   int fast = nums[nums[0]];        two steps in
//   while (slow != fast) { ... }

#include "check.h"

// Provided for you: true iff index idx lies on the cycle, i.e. walking forward
// from idx comes back to idx. Node 0 never does, since nothing points at it.
static bool onCycle(const vector<int>& nums, int idx) {
    if (idx < 0 || idx >= (int)nums.size()) return false;
    int cur = idx;
    for (size_t step = 0; step <= nums.size(); ++step) {
        cur = nums[cur];
        if (cur == idx) return true;
    }
    return false;
}

// Task: run the two pointers until they land on the same index, and return it.
int meetIndex(const vector<int>& nums) {
    // TODO: slow one arrow at a time, fast two, until they are equal
    // >>>
    int slow = nums[0];
    int fast = nums[nums[0]];
    while (slow != fast) {
        slow = nums[slow];
        fast = nums[nums[fast]];
    }
    return slow;
    // <<<
    // STUB: return 0;
}

int main() {
    vector<int> a = {1, 3, 4, 2, 2};
    EXPECT_TRUE(onCycle(a, meetIndex(a)));

    vector<int> b = {3, 1, 3, 4, 2};
    EXPECT_TRUE(onCycle(b, meetIndex(b)));

    vector<int> c = {3, 3, 3, 3, 3};
    EXPECT_TRUE(onCycle(c, meetIndex(c)));

    vector<int> d = {1, 1};
    EXPECT_TRUE(onCycle(d, meetIndex(d)));

    vector<int> e = {2, 5, 9, 6, 9, 3, 8, 9, 7, 1};
    EXPECT_TRUE(onCycle(e, meetIndex(e)));
    CHECK_REPORT();
}
