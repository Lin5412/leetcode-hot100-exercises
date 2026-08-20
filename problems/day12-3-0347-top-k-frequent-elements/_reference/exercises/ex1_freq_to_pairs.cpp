// Exercise 347-1  --  from a frequency map to a vector of pairs
//
// TIPS
//   unordered_map<int, int> freq;
//   ++freq[x];                              count (operator[] inserts a 0 first)
//   for (auto& [val, c] : freq) { ... }      C++17 structured binding; val is the
//                                            key, c is the value, both by reference
//   for (auto& kv : freq) { kv.first; kv.second; }     the pre-C++17 spelling
//
//   pair<int, int> p(3, 7);        p.first == 3, p.second == 7
//   vector<pair<int, int>> items;
//   items.push_back({val, c});     brace-init builds the pair in place
//   items.emplace_back(val, c);    same result, one fewer temporary
//
//   sort(items.begin(), items.end());
//     pairs have a built-in <: compare .first, and only when those tie compare
//     .second. So this sorts by value ascending here.
//
// An unordered_map has NO order. Iterating it twice gives the same order, but it
// is not the insertion order and not the sorted order -- if you need one, sort.

#include "check.h"

// Task: return one {value, count} pair per distinct value of nums, sorted by
// value ascending.
//   countedPairs({1, 1, 1, 2, 2, 3}) -> [(1, 3), (2, 2), (3, 1)]
//   countedPairs({})                 -> []
vector<pair<int, int>> countedPairs(const vector<int>& nums) {
    // TODO: count into a map, copy the map into a vector, sort it
    // >>>
    unordered_map<int, int> freq;
    for (int x : nums) ++freq[x];
    vector<pair<int, int>> items;
    for (auto& [val, c] : freq) items.push_back({val, c});
    sort(items.begin(), items.end());
    return items;
    // <<<
    // STUB: return {};
}

int main() {
    vector<pair<int, int>> want1({{1, 3}, {2, 2}, {3, 1}});
    EXPECT_EQ(countedPairs(vector<int>({1, 1, 1, 2, 2, 3})), want1);

    vector<pair<int, int>> want2({{-4, 1}, {0, 2}, {5, 1}});
    EXPECT_EQ(countedPairs(vector<int>({0, 5, -4, 0})), want2);

    vector<pair<int, int>> want3({{7, 1}});
    EXPECT_EQ(countedPairs(vector<int>({7})), want3);
    CHECK_REPORT();
}
