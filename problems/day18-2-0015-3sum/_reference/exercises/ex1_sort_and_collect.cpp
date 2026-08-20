// Exercise 15-1  --  sorting, and collecting groups into a vector of vectors
//
// TIPS
//   sort(v.begin(), v.end());        <algorithm>. Ascending, IN PLACE, returns
//                                    void -- `v = sort(...)` does not compile.
//   vector<vector<int>> res;         a vector whose elements are vectors
//   res.push_back({a, b, c});        append one inner vector built on the spot;
//                                    the braces build a vector<int> of 3 ints
//   res.push_back(vector<int>({a, b, c}));   the same thing spelled out
//   res.size()                       how many inner vectors
//
//   A parameter declared `vector<int> v` (no &) is the caller's vector COPIED,
//   so sorting it leaves the caller's own vector untouched. Declared
//   `vector<int>& v` it is the caller's vector itself, and sorting it sorts
//   theirs too. Problem 15 hands you a `vector<int>& nums`, so sorting it is
//   allowed and is exactly what you want.

#include "check.h"

// Task 1: return a sorted copy, leaving the caller's vector alone. Note that
// the parameter is already a copy, so there is nothing to copy by hand.
//   sortedCopy({3, 1, 2}) -> [1, 2, 3]
vector<int> sortedCopy(vector<int> v) {
    // TODO: two lines
    // >>>
    sort(v.begin(), v.end());
    return v;
    // <<<
    // STUB: return {};
}

// Task 2: cut v into consecutive groups of three and return them. The length
// of v is always a multiple of 3.
//   groupsOfThree({1, 2, 3, 4, 5, 6}) -> [[1, 2, 3], [4, 5, 6]]
//   groupsOfThree({})                 -> []
vector<vector<int>> groupsOfThree(const vector<int>& v) {
    // TODO: step i by 3 and push one inner vector each time
    // >>>
    vector<vector<int>> res;
    for (int i = 0; i + 2 < (int)v.size(); i += 3) {
        res.push_back({v[i], v[i + 1], v[i + 2]});
    }
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(sortedCopy(vector<int>({3, 1, 2})), vector<int>({1, 2, 3}));
    EXPECT_EQ(sortedCopy(vector<int>({-1, 0, 1, 2, -1, -4})),
              vector<int>({-4, -1, -1, 0, 1, 2}));
    EXPECT_EQ(sortedCopy(vector<int>({})), vector<int>({}));
    vector<int> original = {5, 4};
    vector<int> copySorted = sortedCopy(original);
    EXPECT_EQ(original, vector<int>({5, 4}));
    EXPECT_EQ(copySorted, vector<int>({4, 5}));
    EXPECT_EQ(groupsOfThree(vector<int>({1, 2, 3, 4, 5, 6})),
              vector<vector<int>>({{1, 2, 3}, {4, 5, 6}}));
    EXPECT_EQ(groupsOfThree(vector<int>({7, 8, 9})),
              vector<vector<int>>({{7, 8, 9}}));
    EXPECT_EQ(groupsOfThree(vector<int>({})), vector<vector<int>>({}));
    CHECK_REPORT();
}
