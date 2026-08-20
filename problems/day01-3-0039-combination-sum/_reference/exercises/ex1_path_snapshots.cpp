// Exercise 39-1  --  vector<vector<int>>, and why push_back copies
//
// TIPS
//   vector<vector<int>> res;      a vector whose elements are vector<int>
//   vector<int> path;             the "current partial answer"
//   path.push_back(x);            grow the path
//   path.pop_back();              shrink it back (undo the last choice)
//   res.push_back(path);          store a SNAPSHOT of path
//
//   That last line is the one that matters. push_back copies its argument, so
//   res gets an independent vector<int>; later changes to `path` do not touch
//   what is already inside res. That is exactly why backtracking can reuse one
//   single `path` object for the whole search instead of allocating a new
//   vector at every node.
//
//   for (int x : nums)            range-for over a vector<int>
//   nums.size()                   number of elements (type size_t)

#include "check.h"

// Task 1: return the running prefixes of nums, using ONE path object.
//   prefixPaths({1, 2, 3}) -> [[1], [1, 2], [1, 2, 3]]
//   prefixPaths({})        -> []
vector<vector<int>> prefixPaths(const vector<int>& nums) {
    // TODO: grow path by one element at a time, snapshot after each step
    // >>>
    vector<vector<int>> res;
    vector<int> path;
    for (int x : nums) {
        path.push_back(x);
        res.push_back(path);
    }
    return res;
    // <<<
    // STUB: return {};
}

// Task 2: push every element, snapshot once, then pop everything back off and
// return the final (empty) path together with the snapshot.
// This is the choose / snapshot / un-choose cycle in miniature: proving to
// yourself that the snapshot survives the pops.
//   pushAllThenPopAll({4, 5}) -> ([4, 5], [])   as a pair (snapshot, leftover)
pair<vector<int>, vector<int>> pushAllThenPopAll(const vector<int>& nums) {
    vector<int> path;
    // TODO: fill `snapshot` with a copy of the full path, then empty path again
    // >>>
    for (int x : nums) path.push_back(x);
    vector<int> snapshot = path;
    while (!path.empty()) path.pop_back();
    return {snapshot, path};
    // <<<
    // STUB: vector<int> snapshot;
    // STUB: return {snapshot, path};
}

int main() {
    EXPECT_EQ(prefixPaths(vector<int>({1, 2, 3})),
              vector<vector<int>>({{1}, {1, 2}, {1, 2, 3}}));
    EXPECT_EQ(prefixPaths(vector<int>({})), vector<vector<int>>({}));
    EXPECT_EQ(pushAllThenPopAll(vector<int>({4, 5})),
              make_pair(vector<int>({4, 5}), vector<int>({})));
    CHECK_REPORT();
}
