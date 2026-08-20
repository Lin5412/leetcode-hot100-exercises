// Exercise 560-2  --  unordered_map used as a counter
//
// TIPS
//   unordered_map<int, int> seen;      key -> value, average O(1) lookup
//   ++seen[x];                         operator[] inserts a 0 first if x is absent,
//                                      so this counts correctly the very first time
//   seen.count(x)                      1 if the key exists, 0 if not
//   seen.at(x)                         the value; throws std::out_of_range if absent
//   seen.size()                        how many DISTINCT keys are stored
//   for (auto& kv : seen) { kv.first; kv.second; }    iterate (order is NOT sorted)
//   for (auto& [key, val] : seen) { ... }             same loop, C++17 spelling
//
// Two traps:
//   * seen[x] on a missing key SILENTLY INSERTS a 0. Handy for counting, wrong for
//     asking. To only ask, use seen.count(x) first.
//   * on a `const unordered_map&` parameter operator[] does not even compile,
//     because it would have to insert. Use .count() and .at() there.

#include "check.h"

// Task 1: how many times does key appear in the counter? 0 if it was never counted.
// Note the const reference: seen[key] is not available here.
//   seen = {1 -> 3, 2 -> 1};  countOf(seen, 1) -> 3;  countOf(seen, 9) -> 0
int countOf(const unordered_map<int, int>& seen, int key) {
    // TODO: ask whether the key is there, then read it
    // >>>
    if (seen.count(key) == 0) return 0;
    return seen.at(key);
    // <<<
    // STUB: return -1;
}

// Task 2: count how many times each value occurs in nums.
//   countValues({1, 1, 2}) -> {1 -> 2, 2 -> 1}
unordered_map<int, int> countValues(const vector<int>& nums) {
    // TODO: one range-for and one line in the body
    // >>>
    unordered_map<int, int> seen;
    for (int x : nums) ++seen[x];
    return seen;
    // <<<
    // STUB: return {};
}

int main() {
    vector<int> nums({1, 1, 1, 2, 2, 3});
    unordered_map<int, int> freq = countValues(nums);
    EXPECT_EQ((int)freq.size(), 3);
    EXPECT_EQ(countOf(freq, 1), 3);
    EXPECT_EQ(countOf(freq, 2), 2);
    EXPECT_EQ(countOf(freq, 3), 1);
    EXPECT_EQ(countOf(freq, 99), 0);

    unordered_map<int, int> none = countValues(vector<int>({}));
    EXPECT_EQ((int)none.size(), 0);
    EXPECT_EQ(countOf(none, 1), 0);
    CHECK_REPORT();
}
