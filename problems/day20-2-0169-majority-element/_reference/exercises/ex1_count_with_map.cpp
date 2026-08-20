// Exercise 169-1  --  count occurrences with a hash map (the O(n)-space baseline)
//
// This is the solution anyone writes first: count everything, then take the
// biggest count. It is correct and it is O(n) time -- the only thing wrong with
// it is the O(n) extra memory the follow-up asks you to get rid of.
//
// TIPS
//   unordered_map<int, int> freq;    empty map from a value to how often it was seen
//   ++freq[x];                       operator[] inserts a 0 for a missing key first,
//                                    then ++ turns it into 1
//   freq.at(x)                       read-only lookup, throws if x is absent
//   for (auto& e : freq) { ... }     e.first is the key, e.second is the count
//   for (auto& [value, cnt] : freq)  the same thing with C++17 structured bindings
//
//   The iteration order of an unordered_map is arbitrary. Never depend on it;
//   carry a running best while you scan.
//
//   Do NOT call a local variable `count`. <algorithm> already defines std::count
//   and `using namespace std;` drags it in, so `count = 0;` fails with a message
//   about an "overloaded function" that points nowhere near your real mistake.
//   `cnt`, `hits`, `bestCnt` are all safe.

#include "check.h"

// Task: return the value that occurs most often.
// The input is never empty and the winner is unique.
//   mostFrequent({3, 2, 3})       -> 3
//   mostFrequent({1, 1, 2, 2, 2}) -> 2
int mostFrequent(const vector<int>& nums) {
    // TODO: count every value, then pick the value carrying the largest count
    // >>>
    unordered_map<int, int> freq;
    for (int x : nums) ++freq[x];
    int best = nums[0];
    int bestCnt = 0;
    for (auto& e : freq) {
        if (e.second > bestCnt) {
            best = e.first;
            bestCnt = e.second;
        }
    }
    return best;
    // <<<
    // STUB: return 0;
}

int main() {
    EXPECT_EQ(mostFrequent(vector<int>({3, 2, 3})), 3);
    EXPECT_EQ(mostFrequent(vector<int>({2, 2, 1, 1, 1, 2, 2})), 2);
    EXPECT_EQ(mostFrequent(vector<int>({1, 1, 2, 2, 2})), 2);
    EXPECT_EQ(mostFrequent(vector<int>({7})), 7);
    EXPECT_EQ(mostFrequent(vector<int>({-5, 4, -5})), -5);
    CHECK_REPORT();
}
