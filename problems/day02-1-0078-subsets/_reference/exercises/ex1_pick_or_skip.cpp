// Exercise 78-1  --  the pick / skip recursion
//
// A subset is one yes-or-no decision per element, so the search tree has depth
// n and exactly two branches at every level:
//
//   dfs(i):
//       if i == n:  the decisions are all made; account for the result; return
//       skip nums[i]:  dfs(i + 1)
//       pick nums[i]:  apply it, dfs(i + 1), undo it
//
// That gives 2^n leaves, which is also the number of subsets.
//
// TIPS
//   This is exercise 22-3's two-branch shape, with "apply / undo" acting on a
//   running sum instead of a string. Adding then subtracting the same value is
//   the cheapest possible un-choose.
//   Alternatively, add nums[i] on the way in and pass the new sum as an
//   argument: dfs(i + 1, sum + nums[i]). Then there is nothing to undo at all,
//   because each call owns its own copy of sum. Both styles are worth knowing.

#include "check.h"

// Task: the sum of every subset of nums, in any order.
//   subsetSums({1, 2}) -> [0, 1, 2, 3]   (as a set: {}, {1}, {2}, {1,2})
//   subsetSums({})     -> [0]            (the empty subset still counts)
vector<int> subsetSums(const vector<int>& nums) {
    // TODO: two branches per element, record at i == nums.size()
    // >>>
    vector<int> res;
    int n = (int)nums.size();
    function<void(int, int)> dfs = [&](int i, int sum) {
        if (i == n) {
            res.push_back(sum);
            return;
        }
        dfs(i + 1, sum);
        dfs(i + 1, sum + nums[i]);
    };
    dfs(0, 0);
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_SET_EQ(subsetSums(vector<int>({1, 2})), vector<int>({0, 1, 2, 3}));
    EXPECT_SET_EQ(subsetSums(vector<int>({})), vector<int>({0}));
    EXPECT_SET_EQ(subsetSums(vector<int>({5})), vector<int>({0, 5}));
    EXPECT_SET_EQ(subsetSums(vector<int>({1, 2, 4})),
                  vector<int>({0, 1, 2, 3, 4, 5, 6, 7}));
    EXPECT_EQ(subsetSums(vector<int>({1, 1, 1})).size(), size_t(8));
    CHECK_REPORT();
}
