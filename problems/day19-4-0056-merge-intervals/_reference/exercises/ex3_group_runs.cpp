// Exercise 56-3  --  "append a new group, or grow the last one"
//
// The shape of every sweep that builds groups out of a sequence:
//
//   for each element x:
//       if (result is empty || x cannot continue the last group)
//           start a new group holding x
//       else
//           grow the last group with x
//
// The one C++ fact that makes the `else` branch work:
//
//       res.back()   is a REFERENCE to the last element of res, not a copy.
//
// So `res.back().push_back(x)` grows the group that is already sitting inside
// res. If back() returned a copy, the push_back would land on a temporary and
// vanish -- exactly the kind of silent nothing-happens bug that is hard to see.
// Calling back() on an empty vector is undefined behaviour, which is why the
// `res.empty()` test has to come first and has to be first in the `||`
// (|| short-circuits, so back() is never reached when res is empty).
//
// TIPS
//   vector<vector<int>> res;
//   res.empty()                     true when nothing has been appended yet
//   res.push_back({x});             append a new group already holding x
//   res.back()                      reference to the last group
//   res.back().push_back(x);        grow it
//   res.back().back()               the last element of the last group
//   for (int x : v) { ... }         range-for over the input

#include "check.h"

// Task: split v into runs of consecutive EQUAL values.
//   groupRuns({1, 1, 2, 3, 3, 3}) -> {{1, 1}, {2}, {3, 3, 3}}
//   groupRuns({1, 2, 1})          -> {{1}, {2}, {1}}
//   groupRuns({})                 -> {}
vector<vector<int>> groupRuns(const vector<int>& v) {
    // TODO: new group when x differs from the last value seen, else grow
    // >>>
    vector<vector<int>> res;
    for (int x : v) {
        if (res.empty() || res.back().back() != x) {
            res.push_back({x});
        } else {
            res.back().push_back(x);
        }
    }
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(groupRuns(vector<int>({1, 1, 2, 3, 3, 3})),
              vector<vector<int>>({{1, 1}, {2}, {3, 3, 3}}));
    EXPECT_EQ(groupRuns(vector<int>({1, 2, 1})),
              vector<vector<int>>({{1}, {2}, {1}}));
    EXPECT_EQ(groupRuns(vector<int>({4})), vector<vector<int>>({{4}}));
    EXPECT_EQ(groupRuns(vector<int>({7, 7, 7})), vector<vector<int>>({{7, 7, 7}}));
    EXPECT_EQ(groupRuns(vector<int>({})), vector<vector<int>>({}));
    CHECK_REPORT();
}
