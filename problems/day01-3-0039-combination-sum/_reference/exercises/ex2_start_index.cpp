// Exercise 39-2  --  the `start` index, or how to enumerate combinations
//                 instead of permutations
//
// If every level loops over the whole array you get permutations: [1,2] and
// [2,1] both appear. To count each multiset once you force the picks to move
// forward only, by passing a start index down the recursion:
//
//   dfs(start, ...):
//       for i = start .. n-1:
//           choose nums[i]
//           dfs(?, ...)          <-- the only interesting decision
//           un-choose
//
// TIPS
//   dfs(i + 1) means "the next pick must come strictly after i" -> each element
//   may be used at most once.
//   dfs(i)     means "the next pick may be i again"             -> unlimited reuse.
//   Problem 39 allows unlimited reuse, so this exercise trains the second form.
//   Signature reminder: a lambda taking two ints is function<void(int, int)>.

#include "check.h"

// Task: every non-decreasing (by index) selection of exactly k elements of
// nums, where the same element may be picked again and again.
// nums is already sorted and has no duplicates.
//   combosWithRepeat({1, 2}, 2)    -> [[1,1], [1,2], [2,2]]
//   combosWithRepeat({1, 2, 3}, 1) -> [[1], [2], [3]]
vector<vector<int>> combosWithRepeat(const vector<int>& nums, int k) {
    // TODO: recurse with dfs(i), not dfs(i + 1)
    // >>>
    vector<vector<int>> res;
    vector<int> path;
    function<void(int)> dfs = [&](int start) {
        if ((int)path.size() == k) {
            res.push_back(path);
            return;
        }
        for (int i = start; i < (int)nums.size(); ++i) {
            path.push_back(nums[i]);
            dfs(i);
            path.pop_back();
        }
    };
    dfs(0);
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(combosWithRepeat(vector<int>({1, 2}), 2),
              vector<vector<int>>({{1, 1}, {1, 2}, {2, 2}}));
    EXPECT_EQ(combosWithRepeat(vector<int>({1, 2, 3}), 1),
              vector<vector<int>>({{1}, {2}, {3}}));
    EXPECT_EQ(combosWithRepeat(vector<int>({5}), 3),
              vector<vector<int>>({{5, 5, 5}}));
    EXPECT_EQ(combosWithRepeat(vector<int>({1, 2, 3}), 2).size(), size_t(6));
    CHECK_REPORT();
}
