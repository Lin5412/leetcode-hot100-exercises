// Exercise 55-1  --  keeping a running maximum during one scan
//
// Every greedy scan in #55, #121 and #763 is the same shape: one
// accumulator variable that only ever gets better as you walk left to right.
//
// TIPS
//   int best = INT_MIN;                a plain int accumulator (INT_MIN / INT_MAX
//                                      come from <climits>, already included)
//   best = max(best, x);               <algorithm>'s max, two arguments, returns
//                                      the larger one; assign it back yourself
//   for (int x : nums) { ... }         range-for, x is each element in order
//   for (int i = 0; i < (int)nums.size(); ++i) { ... }
//                                      index-for. size() is size_t (unsigned), so
//                                      compare it against an int only through the
//                                      (int) cast written above, or -Wall complains
//   vector<int> out;                   empty vector
//   out.push_back(best);               append one element at the end
//
// Do NOT name a local variable max / min / count / size / find / data. With
// `using namespace std;` those names collide with std functions, and the
// resulting error message will not even mention your variable.

#include "check.h"

// Task 1: out[i] = the largest value among nums[0..i].
//   prefixMax({3, 1, 4, 1, 5}) -> {3, 3, 4, 4, 5}
//   prefixMax({})              -> {}
vector<int> prefixMax(const vector<int>& nums) {
    // TODO: one accumulator, push it after every update
    // >>>
    vector<int> out;
    int best = INT_MIN;
    for (int x : nums) {
        best = max(best, x);
        out.push_back(best);
    }
    return out;
    // <<<
    // STUB: return {};
}

// Task 2: standing on index i you may jump up to nums[i] steps, so from index i
// you can land anywhere up to index i + nums[i]. Ignoring whether index i is
// itself reachable, return the largest i + nums[i] over the whole array.
//   farthestReach({2, 3, 1, 1, 4}) -> 8      (i = 4: 4 + 4)
//   farthestReach({0})             -> 0
int farthestReach(const vector<int>& nums) {
    // TODO: same accumulator pattern, but the value scanned is i + nums[i]
    // >>>
    int best = 0;
    for (int i = 0; i < (int)nums.size(); ++i) {
        best = max(best, i + nums[i]);
    }
    return best;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(prefixMax(vector<int>({3, 1, 4, 1, 5})), vector<int>({3, 3, 4, 4, 5}));
    EXPECT_EQ(prefixMax(vector<int>({2, 2, 1})), vector<int>({2, 2, 2}));
    EXPECT_EQ(prefixMax(vector<int>({})), vector<int>({}));
    EXPECT_EQ(farthestReach(vector<int>({2, 3, 1, 1, 4})), 8);
    EXPECT_EQ(farthestReach(vector<int>({3, 2, 1, 0, 4})), 8);
    EXPECT_EQ(farthestReach(vector<int>({0})), 0);
    CHECK_REPORT();
}
