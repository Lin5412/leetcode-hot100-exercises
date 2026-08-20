// Exercise 287-3  --  Floyd phase 2: from the meeting point to the entrance
//
// Send one pointer back to index 0, leave the other sitting at the meeting point,
// and now move BOTH one arrow at a time. Where they meet again is the entrance of
// the cycle -- the first node that has two arrows coming into it, which is exactly
// the index equal to the duplicated value.
//
// Why the distances work out (the identity you already met on #142): let a be the
// number of steps from the start to the entrance, b the steps from the entrance to
// the meeting point, and L the cycle length. When they met, slow had walked a + b
// and fast 2(a + b), and fast's extra distance is a whole number of laps, so
// a + b = mL. Therefore a = mL - b: walking a more steps from the meeting point
// lands on the entrance too, and a steps from index 0 is the entrance by
// definition. Both pointers arrive at the same time.
//
// TIPS
//   int p = 0;                  one pointer restarts at index 0
//   int q = meet;               the other stays where phase 1 stopped
//   p = nums[p];                one arrow, same speed for both now
//   while (p != q) { ... }
//
// The entrance is unique, so this exercise checks the exact value.

#include "check.h"

// Provided for you: phase 1 from exercise 2.
static int meetOf(const vector<int>& nums) {
    int slow = nums[0];
    int fast = nums[nums[0]];
    while (slow != fast) {
        slow = nums[slow];
        fast = nums[nums[fast]];
    }
    return slow;
}

// Task: given a meeting index on the cycle, return the entrance index.
//   nums = {1, 3, 4, 2, 2}, the cycle is 2 -> 4 -> 2 and the entrance is 2
int cycleEntrance(const vector<int>& nums, int meet) {
    // TODO: one pointer from 0, one from meet, both one arrow at a time
    // >>>
    int p = 0;
    int q = meet;
    while (p != q) {
        p = nums[p];
        q = nums[q];
    }
    return p;
    // <<<
    // STUB: return -1;
}

int main() {
    vector<int> a = {1, 3, 4, 2, 2};
    EXPECT_EQ(cycleEntrance(a, meetOf(a)), 2);

    vector<int> b = {3, 1, 3, 4, 2};
    EXPECT_EQ(cycleEntrance(b, meetOf(b)), 3);

    vector<int> c = {3, 3, 3, 3, 3};
    EXPECT_EQ(cycleEntrance(c, meetOf(c)), 3);

    vector<int> d = {1, 1};
    EXPECT_EQ(cycleEntrance(d, meetOf(d)), 1);

    vector<int> e = {2, 5, 9, 6, 9, 3, 8, 9, 7, 1};
    EXPECT_EQ(cycleEntrance(e, meetOf(e)), 9);
    CHECK_REPORT();
}
