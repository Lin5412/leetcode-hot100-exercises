// Exercise 78-2  --  the same 2^n decisions, written as bits
//
// n yes-or-no decisions are exactly the n bits of an integer in [0, 2^n).
// So the whole recursion of exercise 1 can be replaced by one flat loop over
// mask = 0 .. 2^n - 1, reading bit i of mask to decide about nums[i].
//
// TIPS
//   1 << n            2 to the power n. Beware: this is an int shift, fine up
//                     to n = 30 or so; problem 78 caps n at 10.
//   mask >> i & 1     bit i of mask, as 0 or 1. Shift binds tighter than &,
//                     so the parentheses are optional, but (mask >> i) & 1 is
//                     easier to read.
//   mask & (1 << i)   the same test, non-zero when the bit is set.
//   Bit 0 is the lowest bit, so mask = 5 = binary 101 means "take nums[0] and
//   nums[2], skip nums[1]".

#include "check.h"

// Task: decode one mask into the subset it describes, in index order.
//   maskToSubset({1, 2, 3}, 0) -> []
//   maskToSubset({1, 2, 3}, 5) -> [1, 3]
//   maskToSubset({1, 2, 3}, 7) -> [1, 2, 3]
vector<int> maskToSubset(const vector<int>& nums, int mask) {
    // TODO: keep nums[i] when bit i of mask is set
    // >>>
    vector<int> res;
    for (int i = 0; i < (int)nums.size(); ++i) {
        if (mask >> i & 1) res.push_back(nums[i]);
    }
    return res;
    // <<<
    // STUB: return {};
}

// Task 2: how many masks are there for n elements? One line.
//   maskCount(3) -> 8
int maskCount(int n) {
    // TODO: one shift
    // >>>
    return 1 << n;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(maskToSubset(vector<int>({1, 2, 3}), 0), vector<int>({}));
    EXPECT_EQ(maskToSubset(vector<int>({1, 2, 3}), 5), vector<int>({1, 3}));
    EXPECT_EQ(maskToSubset(vector<int>({1, 2, 3}), 7), vector<int>({1, 2, 3}));
    EXPECT_EQ(maskToSubset(vector<int>({9, 8}), 2), vector<int>({8}));
    EXPECT_EQ(maskCount(0), 1);
    EXPECT_EQ(maskCount(3), 8);
    EXPECT_EQ(maskCount(10), 1024);
    CHECK_REPORT();
}
