// Exercise 152-1  --  the "ending exactly here" state
//
// The robber's state was "best over the first i+1 houses", and its answer was
// the last cell. That shape does not work for a subarray problem, because a
// subarray has to be contiguous and the cell has to remember whether the run is
// still alive. So the state changes to:
//
//     best[i] means "the largest sum of a subarray that ENDS exactly at index i"
//
// Ending exactly at i leaves only two options, since the subarray must be
// contiguous: either it is just nums[i] on its own, or it is the best run ending
// at i-1 with nums[i] glued on.
//
//     best[i] = max(nums[i], best[i-1] + nums[i])
//
// The price of this state is that the answer is NOT best[n-1] any more -- the
// best subarray ends wherever it likes. The answer is the maximum over the whole
// table. That is the trade every "ending here" state makes, and forgetting it is
// the single most common bug in this family (problems 152, 300, 53 all share it).
//
// One more trap this exercise exists to trigger: start the running answer at
// nums[0], never at 0. An array that is all negative has a negative answer, and
// a 0 start silently reports 0.
//
// TIPS
//   int n = (int)nums.size();
//   vector<int> best(n, 0);
//   best[0] = nums[0];
//   best[i] = max(nums[i], best[i - 1] + nums[i]);
//   *max_element(cells.begin(), cells.end())
//       max_element returns an ITERATOR to the largest element, so the leading
//       * is what turns it into the value. It is undefined on an empty range,
//       so only call it on a container you know is non-empty.
//   A hand-written loop `for (int x : cells) res = max(res, x);` with res
//   initialised to cells[0] is just as good.

#include "check.h"

// Task 1: the table of best sums ending at each index.
//   sumEndingHere({-2, 1, -3, 4, -1, 2, 1, -5, 4})
//       -> [-2, 1, -2, 4, 3, 5, 6, 1, 5]
//   sumEndingHere({}) -> []
vector<int> sumEndingHere(const vector<int>& nums) {
    // TODO: cell 0 is nums[0]; every later cell either restarts or extends
    // >>>
    int n = (int)nums.size();
    vector<int> best(n, 0);
    if (n == 0) return best;
    best[0] = nums[0];
    for (int i = 1; i < n; ++i) {
        best[i] = max(nums[i], best[i - 1] + nums[i]);
    }
    return best;
    // <<<
    // STUB: return {};
}

// Task 2: the answer, given a finished table. The caller guarantees the table is
// not empty.
//   bestOverAll({-2, 1, -2, 4, 3, 5, 6, 1, 5}) -> 6      NOT the last cell, 5
int bestOverAll(const vector<int>& cells) {
    // TODO: the largest cell anywhere in the table
    // >>>
    return *max_element(cells.begin(), cells.end());
    // <<<
    // STUB: return 0;
}

int main() {
    EXPECT_EQ(sumEndingHere(vector<int>({-2, 1, -3, 4, -1, 2, 1, -5, 4})),
              vector<int>({-2, 1, -2, 4, 3, 5, 6, 1, 5}));
    EXPECT_EQ(sumEndingHere(vector<int>({1, 2, 3})), vector<int>({1, 3, 6}));
    EXPECT_EQ(sumEndingHere(vector<int>({-3, -1, -2})), vector<int>({-3, -1, -2}));
    EXPECT_EQ(sumEndingHere(vector<int>({5})), vector<int>({5}));
    EXPECT_EQ(sumEndingHere(vector<int>({})), vector<int>({}));

    vector<int> cells = {-2, 1, -2, 4, 3, 5, 6, 1, 5};
    EXPECT_EQ(bestOverAll(cells), 6);

    // All negative: the answer is negative too, and it is not the last cell.
    vector<int> negs = {-3, -1, -2};
    EXPECT_EQ(bestOverAll(negs), -1);

    vector<int> one = {7};
    EXPECT_EQ(bestOverAll(one), 7);
    CHECK_REPORT();
}
