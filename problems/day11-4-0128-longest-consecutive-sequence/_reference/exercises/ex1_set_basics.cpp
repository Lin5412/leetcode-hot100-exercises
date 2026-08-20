// Exercise 128-1  --  unordered_set: membership in O(1), duplicates gone
//
// A set is a map without values: it answers "is this in here?" and nothing else.
// When all you need is membership, do not carry a map with dummy values around.
//
// TIPS
//   unordered_set<int> seen(nums.begin(), nums.end());
//                                      build it straight from a vector; every
//                                      duplicate collapses into one element
//   unordered_set<int> seen;           or start empty and fill it yourself
//   seen.insert(x);                    add one value; adding it twice changes nothing
//   seen.count(x)                      1 if present, 0 if not. THERE IS NO
//                                      operator[] on a set
//   seen.size()                        number of distinct values (size_t)
//   for (int x : seen) { ... }         range-for over the elements. The order is
//                                      neither sorted nor the insertion order
//
// The two-iterator constructor on the first line is the standard way to turn any
// container into a set. It is the same iterator pair that sort() takes.

#include "check.h"

// Task 1: sum of the DISTINCT values of nums.
//   sumOfDistinct({1, 2, 2, 3}) -> 6
//   sumOfDistinct({5, 5, 5})    -> 5
int sumOfDistinct(const vector<int>& nums) {
    // TODO: build a set, then walk the set
    // >>>
    unordered_set<int> seen(nums.begin(), nums.end());
    int total = 0;
    for (int x : seen) {
        total += x;
    }
    return total;
    // <<<
    // STUB: return -1;
}

// Task 2: does nums contain x?
//   containsValue({1, 2}, 2) -> true
//   containsValue({1, 2}, 3) -> false
bool containsValue(const vector<int>& nums, int x) {
    // TODO: count() on the set
    // >>>
    unordered_set<int> seen(nums.begin(), nums.end());
    return seen.count(x) > 0;
    // <<<
    // STUB: return false;
}

int main() {
    EXPECT_EQ(sumOfDistinct(vector<int>({1, 2, 2, 3})), 6);
    EXPECT_EQ(sumOfDistinct(vector<int>({5, 5, 5})), 5);
    EXPECT_EQ(sumOfDistinct(vector<int>({})), 0);
    EXPECT_TRUE(containsValue(vector<int>({1, 2}), 2));
    EXPECT_TRUE(containsValue(vector<int>({-3, 0}), -3));
    EXPECT_FALSE(containsValue(vector<int>({1, 2}), 3));
    EXPECT_FALSE(containsValue(vector<int>({}), 0));
    CHECK_REPORT();
}
