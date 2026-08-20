// Exercise 75-1  --  the two-pass counting solution, in two halves
//
// Only three distinct values exist, so the array carries no information beyond
// "how many 0s, how many 1s, how many 2s". Count them, then write the answer
// back. That is a legitimate O(n) solution and the one the official hints
// describe; the one-pass version is the follow-up.
//
// Note the trick in the counting half: the VALUE is the INDEX. v[i] is 0, 1 or
// 2, and those are exactly the slots of the tally array, so
//     ++t[v[i]];
// needs no if / else chain at all. Whenever the values of an array are small
// non-negative integers, indexing by the value is the reflex to have.
//
// TIPS
//   vector<int> t(3, 0);            three ints, all initialised to 0
//   ++t[v[i]];                      or  t[x] += 1;  inside a range-for
//   vector<int> out;
//   out.insert(out.end(), k, x);    append k copies of x -- one line per colour
//   for (int i = 0; i < k; ++i) out.push_back(x);      the same thing by hand
//   Do not name the tally `count`: `using namespace std;` makes that name refer
//   to std::count, and the error you get talks about overloaded functions
//   rather than about your variable.

#include "check.h"

// Task 1: how many 0s, 1s and 2s, as a 3-element vector.
//   tally3({2, 0, 2, 1, 1, 0}) -> {2, 2, 2}
//   tally3({0})                -> {1, 0, 0}
vector<int> tally3(const vector<int>& v) {
    // TODO: index the tally by the value itself
    // >>>
    vector<int> t(3, 0);
    for (int x : v) ++t[x];
    return t;
    // <<<
    // STUB: return {};
}

// Task 2: rebuild the sorted array from such a tally.
//   rebuild({2, 2, 2}) -> {0, 0, 1, 1, 2, 2}
//   rebuild({1, 0, 2}) -> {0, 2, 2}
vector<int> rebuild(const vector<int>& t) {
    // TODO: t[0] zeros, then t[1] ones, then t[2] twos
    // >>>
    vector<int> out;
    for (int value = 0; value < 3; ++value) {
        out.insert(out.end(), t[value], value);
    }
    return out;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(tally3(vector<int>({2, 0, 2, 1, 1, 0})), vector<int>({2, 2, 2}));
    EXPECT_EQ(tally3(vector<int>({2, 0, 1})), vector<int>({1, 1, 1}));
    EXPECT_EQ(tally3(vector<int>({0})), vector<int>({1, 0, 0}));
    EXPECT_EQ(tally3(vector<int>({})), vector<int>({0, 0, 0}));

    EXPECT_EQ(rebuild(vector<int>({2, 2, 2})), vector<int>({0, 0, 1, 1, 2, 2}));
    EXPECT_EQ(rebuild(vector<int>({1, 0, 2})), vector<int>({0, 2, 2}));
    EXPECT_EQ(rebuild(vector<int>({0, 3, 0})), vector<int>({1, 1, 1}));
    EXPECT_EQ(rebuild(vector<int>({0, 0, 0})), vector<int>({}));
    CHECK_REPORT();
}
