// Exercise 55-2  --  the stop condition: an index the scan can never stand on
//
// Exercise 1 computed the farthest landing point while pretending every index is
// reachable. That is wrong: you can only jump FROM an index you already reached.
//
// Walk i = 0, 1, 2, ... and keep `reach` = the farthest index reachable using
// only the indices seen so far (reach starts at 0, because you start standing on
// index 0):
//
//     if (i > reach)   -> index i is beyond everything reachable, the walk is
//                         over, nothing further can ever be reached either
//     otherwise        -> index i is reachable, so it may extend the reach:
//                         reach = max(reach, i + nums[i]);
//
// TIPS
//   return i;                          leave the function early from inside a loop
//   for (int i = 0; i < (int)nums.size(); ++i) { ... }
//   reach = max(reach, i + nums[i]);
//
// Note the order inside the loop body: test first, then extend. Extending first
// would let index i pay for its own reachability.

#include "check.h"

// Task: return the smallest index that cannot be reached, or -1 if every index
// of nums can be reached.
//   firstUnreachableIndex({2, 3, 1, 1, 4}) -> -1
//   firstUnreachableIndex({3, 2, 1, 0, 4}) -> 4   (reach never passes 3)
//   firstUnreachableIndex({0, 1})          -> 1   (nums[0] == 0, you cannot move)
int firstUnreachableIndex(const vector<int>& nums) {
    // TODO: scan with `reach`, bail out at the first index that is out of reach
    // >>>
    int reach = 0;
    for (int i = 0; i < (int)nums.size(); ++i) {
        if (i > reach) return i;
        reach = max(reach, i + nums[i]);
    }
    return -1;
    // <<<
    // STUB: return 0;
}

int main() {
    EXPECT_EQ(firstUnreachableIndex(vector<int>({2, 3, 1, 1, 4})), -1);
    EXPECT_EQ(firstUnreachableIndex(vector<int>({3, 2, 1, 0, 4})), 4);
    EXPECT_EQ(firstUnreachableIndex(vector<int>({0})), -1);
    EXPECT_EQ(firstUnreachableIndex(vector<int>({0, 1})), 1);
    EXPECT_EQ(firstUnreachableIndex(vector<int>({1, 0, 0})), 2);
    EXPECT_EQ(firstUnreachableIndex(vector<int>({2, 0, 0})), -1);
    CHECK_REPORT();
}
