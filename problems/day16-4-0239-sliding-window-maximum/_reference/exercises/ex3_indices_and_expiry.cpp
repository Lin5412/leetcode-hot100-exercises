// Exercise 239-3  --  store indices, and throw away the ones that left the window
//
// Exercise 2 stored values. That is not enough for a sliding window: when the
// window moves right, you must drop the element that fell off the LEFT end, and
// a bare value does not tell you where it sits. So the deque stores indices, and
// the values are read back as nums[index]. Two invariants, one per end:
//
//   back  -- nums[dq[0]] >= nums[dq[1]] >= ... (same rule as exercise 2, on values
//            read through the index)
//   front -- dq[0] is the index of the maximum of the current window, so it must
//            be dropped once it falls out on the left
//
// dq is always increasing as a sequence of indices, so only the front can be
// stale, and one `if` is enough for the expiry check in the real problem.
//
// TIPS
//   deque<int> dq;             dq.push_back(i);   dq.pop_back();   dq.pop_front();
//   dq.back()                  the last INDEX in the deque
//   nums[dq.back()]            the value that index points at
//   dq.front()                 the first index; nums[dq.front()] is the maximum
//   vector<int>(dq.begin(), dq.end())    copy the deque out, front first
//   Both parameters named `idx` come in as a deque already, so you can work on
//   them directly and just convert on the way out.

#include "check.h"

// Task 1: exercise 2's rule, written on indices. Pop from the back while the value
// the back index points at is smaller than nums[i], then push i. Return the
// resulting indices, front first.
//   nums = {1, 3, -1, -3, 5}
//   pushIndex(nums, {1, 2}, 3) -> [1, 2, 3]   (nums[2] = -1 > -3, nothing dies)
//   pushIndex(nums, {1, 2}, 4) -> [4]         (5 kills both -1 and 3)
vector<int> pushIndex(const vector<int>& nums, deque<int> idx, int i) {
    // TODO: same while loop as exercise 2, comparing nums[dq.back()] with nums[i]
    // >>>
    while (!idx.empty() && nums[idx.back()] < nums[i]) idx.pop_back();
    idx.push_back(i);
    return vector<int>(idx.begin(), idx.end());
    // <<<
    // STUB: return {};
}

// Task 2: the window now starts at index `left`. Drop every index at the FRONT
// that is smaller than left, and return what is left, front first.
//   dropExpired({0, 2, 3}, 2) -> [2, 3]
//   dropExpired({0, 2, 3}, 4) -> []
vector<int> dropExpired(deque<int> idx, int left) {
    // TODO: pop_front while the front index is out of the window
    // >>>
    while (!idx.empty() && idx.front() < left) idx.pop_front();
    return vector<int>(idx.begin(), idx.end());
    // <<<
    // STUB: return {-1};
}

int main() {
    vector<int> nums({1, 3, -1, -3, 5});
    deque<int> two({1, 2});
    EXPECT_EQ(pushIndex(nums, two, 3), vector<int>({1, 2, 3}));
    EXPECT_EQ(pushIndex(nums, two, 4), vector<int>({4}));
    deque<int> one({0});
    EXPECT_EQ(pushIndex(nums, one, 1), vector<int>({1}));
    deque<int> none;
    EXPECT_EQ(pushIndex(nums, none, 0), vector<int>({0}));

    deque<int> idx({0, 2, 3});
    EXPECT_EQ(dropExpired(idx, 2), vector<int>({2, 3}));
    EXPECT_EQ(dropExpired(idx, 0), vector<int>({0, 2, 3}));
    EXPECT_EQ(dropExpired(idx, 3), vector<int>({3}));
    EXPECT_EQ(dropExpired(idx, 4), vector<int>({}));
    CHECK_REPORT();
}
