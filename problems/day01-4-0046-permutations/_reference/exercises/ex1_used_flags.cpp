// Exercise 46-1  --  vector<bool> as a "already taken" marker
//
// A permutation may use every element, but each one only once, and in any
// order. So `start` (exercise 39-2) is the wrong tool: nothing is forbidden by
// position, only by having been taken already. The standard marker is a
// parallel array of flags.
//
// TIPS
//   vector<bool> used(n, false);   n flags, all false
//   used[i] = true;                take element i
//   used[i] = false;               give it back
//   nums.size()                    n, of type size_t
//   for (int i = 0; i < (int)nums.size(); ++i)   index loop, cast to silence
//                                                the signed/unsigned warning
//
//   count(v.begin(), v.end(), x)   how many elements of v equal x, from
//                                  <algorithm>; returns a signed size type, so
//                                  cast to int if you want an int
//
//   vector<bool> is a special case in C++: it packs bits, so `used[i]` is not
//   a real bool&. Reading and assigning work exactly as you expect, which is
//   all this problem needs, but do not try to bind `bool& f = used[i];`.

#include "check.h"

// Task 1: the values whose flag is false, in index order.
//   available({10, 20, 30}, {false, true, false}) -> [10, 30]
vector<int> available(const vector<int>& nums, const vector<bool>& used) {
    // TODO: index loop, keep the ones not marked
    // >>>
    vector<int> res;
    for (int i = 0; i < (int)nums.size(); ++i) {
        if (!used[i]) res.push_back(nums[i]);
    }
    return res;
    // <<<
    // STUB: return {};
}

// Task 2: mark index i as taken, report how many are now taken, then unmark it
// and report again. Return the two counts as a pair.
//   takeAndRelease(3, 1) -> (1, 0)
pair<int, int> takeAndRelease(int n, int i) {
    vector<bool> used(n, false);
    // TODO: set the flag, count, clear the flag, count again
    // >>>
    used[i] = true;
    int after = (int)count(used.begin(), used.end(), true);
    used[i] = false;
    int back = (int)count(used.begin(), used.end(), true);
    return {after, back};
    // <<<
    // STUB: return {-1, -1};
}

int main() {
    EXPECT_EQ(available(vector<int>({10, 20, 30}), vector<bool>({false, true, false})),
              vector<int>({10, 30}));
    EXPECT_EQ(available(vector<int>({1, 2}), vector<bool>({true, true})),
              vector<int>({}));
    EXPECT_EQ(takeAndRelease(3, 1), make_pair(1, 0));
    EXPECT_EQ(takeAndRelease(1, 0), make_pair(1, 0));
    CHECK_REPORT();
}
