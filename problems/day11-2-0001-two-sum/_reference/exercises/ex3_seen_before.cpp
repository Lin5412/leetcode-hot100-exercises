// Exercise 1-3  --  ask the map BEFORE you insert the current element
//
// The pattern behind almost every one-pass hash solution:
//
//     for each element in order:
//         ask the map about something              <-- only the EARLIER elements
//         insert the current element into the map  <-- so it can answer later
//
// The order of those two lines is the whole trick. Insert first and the current
// element becomes visible to its own question, which is how "find two elements"
// silently degenerates into "find one element twice".
//
// TIPS
//   unordered_map<int, int> seen;      value -> the index it was first seen at
//   if (seen.count(nums[i])) return i;
//   seen[nums[i]] = i;
//   for (int i = 0; i < (int)nums.size(); ++i) { ... }
//
// Here the map's value is an index, which is why this is a map and not a set.

#include "check.h"

// Task: return the index of the first element that has already appeared earlier
// in nums, or -1 if every element is distinct.
//   firstRepeatIndex({5, 1, 5, 2}) -> 2      (nums[2] repeats nums[0])
//   firstRepeatIndex({1, 2, 3})    -> -1
int firstRepeatIndex(const vector<int>& nums) {
    // TODO: ask, then insert
    // >>>
    unordered_map<int, int> seen;
    for (int i = 0; i < (int)nums.size(); ++i) {
        if (seen.count(nums[i])) return i;
        seen[nums[i]] = i;
    }
    return -1;
    // <<<
    // STUB: return 0;
}

int main() {
    EXPECT_EQ(firstRepeatIndex(vector<int>({5, 1, 5, 2})), 2);
    EXPECT_EQ(firstRepeatIndex(vector<int>({4, 4})), 1);
    EXPECT_EQ(firstRepeatIndex(vector<int>({2, 7, 11, 2})), 3);
    EXPECT_EQ(firstRepeatIndex(vector<int>({1, 2, 3})), -1);
    EXPECT_EQ(firstRepeatIndex(vector<int>({})), -1);
    CHECK_REPORT();
}
