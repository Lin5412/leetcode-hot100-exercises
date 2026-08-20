// Exercise 1-2  --  counting with a map, and walking a map
//
// Counting is the one place where operator[]'s silent insertion is a feature:
// `++freq[x]` on an unseen x first creates the entry with value 0, then
// increments it to 1. That is the whole counting idiom.
//
// TIPS
//   unordered_map<int, int> freq;      value -> how many times it occurred
//   ++freq[x];                         count one occurrence of x (freq[x]++ too)
//   freq.size()                        number of DISTINCT keys, as size_t
//   return (int)freq.size();           cast before returning it as int
//
//   for (auto& kv : freq) {            walk every entry; `auto&` avoids copying
//       kv.first                       the key
//       kv.second                      the value
//   }
//   for (auto& [k, v] : freq) { ... }  C++17 structured binding, the same loop
//                                      with the two halves already named
//
// The walk order of an unordered_map is arbitrary: it is neither insertion order
// nor sorted order, and you must never depend on it.

#include "check.h"

// Task 1: return how many times the most frequent value occurs. Empty input -> 0.
//   maxFrequency({1, 2, 2, 3, 2}) -> 3
//   maxFrequency({5})             -> 1
int maxFrequency(const vector<int>& nums) {
    // TODO: count into a map, then walk the map for the largest count
    // >>>
    unordered_map<int, int> freq;
    for (int x : nums) {
        ++freq[x];
    }
    int best = 0;
    for (auto& kv : freq) {
        best = max(best, kv.second);
    }
    return best;
    // <<<
    // STUB: return -1;
}

// Task 2: return how many distinct values nums contains.
//   countDistinctValues({1, 2, 2, 3, 2}) -> 3
int countDistinctValues(const vector<int>& nums) {
    // TODO: the map already knows this without any loop over it
    // >>>
    unordered_map<int, int> freq;
    for (int x : nums) {
        ++freq[x];
    }
    return (int)freq.size();
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(maxFrequency(vector<int>({1, 2, 2, 3, 2})), 3);
    EXPECT_EQ(maxFrequency(vector<int>({5})), 1);
    EXPECT_EQ(maxFrequency(vector<int>({4, 4, 7, 7})), 2);
    EXPECT_EQ(maxFrequency(vector<int>({})), 0);
    EXPECT_EQ(countDistinctValues(vector<int>({1, 2, 2, 3, 2})), 3);
    EXPECT_EQ(countDistinctValues(vector<int>({8, 8, 8})), 1);
    EXPECT_EQ(countDistinctValues(vector<int>({})), 0);
    CHECK_REPORT();
}
