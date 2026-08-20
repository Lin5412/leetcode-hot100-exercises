// Exercise 56-1  --  sort with your own comparator (pure syntax, no algorithm)
//
// `sort` from <algorithm> takes a half-open iterator range and, optionally, a
// comparator that answers one question: "must a come BEFORE b?"
//
//   sort(v.begin(), v.end());          ascending, the built-in < is used
//   sort(v.begin(), v.end(), cmp);     cmp decides
//
// A lambda is a function written inline, with no name:
//
//       [](int a, int b) { return a > b; }
//       ^^ ^^^^^^^^^^^^   ^^^^^^^^^^^^^^^
//       |  parameters     body
//       capture list -- empty here, the body uses nothing from the enclosing
//       function. `[&]` would capture everything around it by reference.
//
// TIPS -- copy these two lines, they are all you need.
//
//   sort(v.begin(), v.end(), [](int a, int b) { return a > b; });
//
//   sort(v.begin(), v.end(),
//        [](const vector<int>& a, const vector<int>& b) { return a[0] < b[0]; });
//
//   The `;` at the very end belongs to the sort CALL. The lambda's closing }
//   does not end the statement, and leaving that ; off is the single most
//   common first-time error with lambdas.
//   Take each element as `const vector<int>&`, not by value, so the comparator
//   does not copy a vector on every single comparison.
//   The comparator must express a STRICT order: `<`, never `<=`. With `<=`,
//   sort is allowed to run off the end of the array and crash.

#include "check.h"

// Task 1: sort descending.
//   sortDesc({3, 1, 2}) -> {3, 2, 1}
vector<int> sortDesc(vector<int> v) {
    // TODO: one sort call with a lambda
    // >>>
    sort(v.begin(), v.end(), [](int a, int b) { return a > b; });
    return v;
    // <<<
    // STUB: return v;
}

// Task 2: sort a vector of intervals by their left endpoint, ascending.
//   sortByFirst({{8, 10}, {1, 3}}) -> {{1, 3}, {8, 10}}
vector<vector<int>> sortByFirst(vector<vector<int>> v) {
    // TODO: one sort call with a lambda comparing a[0] against b[0]
    // >>>
    sort(v.begin(), v.end(),
         [](const vector<int>& a, const vector<int>& b) { return a[0] < b[0]; });
    return v;
    // <<<
    // STUB: return v;
}

int main() {
    EXPECT_EQ(sortDesc(vector<int>({3, 1, 2})), vector<int>({3, 2, 1}));
    EXPECT_EQ(sortDesc(vector<int>({-1, 5, 5, 0})), vector<int>({5, 5, 0, -1}));
    EXPECT_EQ(sortDesc(vector<int>({7})), vector<int>({7}));

    vector<vector<int>> in1 = {{8, 10}, {1, 3}, {2, 6}};
    EXPECT_EQ(sortByFirst(in1), vector<vector<int>>({{1, 3}, {2, 6}, {8, 10}}));

    vector<vector<int>> in2 = {{4, 7}, {1, 4}};
    EXPECT_EQ(sortByFirst(in2), vector<vector<int>>({{1, 4}, {4, 7}}));

    CHECK_REPORT();
}
