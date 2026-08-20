// Exercise 239-2  --  the monotonic (non-increasing) deque
//
// The whole trick of #239 lives in one rule. Feed the values in one at a time
// and keep the deque non-increasing from front to back:
//
//     while (!dq.empty() && dq.back() < x) dq.pop_back();
//     dq.push_back(x);
//
// Why it is allowed to throw those elements away: if x enters the window after
// them and is bigger than them, then for every window that still contains them
// x is also there and is larger. They can never be the answer again, so they are
// dead. Each value is pushed once and popped at most once, hence O(n) total.
//
// Equal values are kept (the test is `<`, not `<=`). Both work for the maximum;
// keeping them makes exercise 3 easier to reason about.
//
// TIPS
//   deque<int> dq;             dq.push_back(x);   dq.pop_back();
//   dq.back()                  dq.front()         dq.empty()
//   vector<int>(dq.begin(), dq.end())    copy the deque out, front first
//   A while loop, not an if: one new value can kill several smaller ones.

#include "check.h"

// Task 1: apply the rule above to every element of v in order and return the
// final deque contents, front first.
//   keepDecreasing({1, 3, -1, -3, 5, 3, 6, 7}) -> [7]
//   keepDecreasing({5, 4, 3})                  -> [5, 4, 3]
//   keepDecreasing({2, 2, 1})                  -> [2, 2, 1]
vector<int> keepDecreasing(const vector<int>& v) {
    // TODO: pop every back element smaller than the incoming one, then push it
    // >>>
    deque<int> dq;
    for (int x : v) {
        while (!dq.empty() && dq.back() < x) dq.pop_back();
        dq.push_back(x);
    }
    return vector<int>(dq.begin(), dq.end());
    // <<<
    // STUB: return {};
}

// Task 2: same rule, but after each element record dq.front(). That front is
// always the largest value seen so far, which is the property #239 exploits.
//   runningMax({1, 3, -1, -3, 5, 3, 6, 7}) -> [1, 3, 3, 3, 5, 5, 6, 7]
//   runningMax({4, 4, 2})                  -> [4, 4, 4]
vector<int> runningMax(const vector<int>& v) {
    // TODO: same loop as task 1, plus one push_back into the result per element
    // >>>
    deque<int> dq;
    vector<int> res;
    for (int x : v) {
        while (!dq.empty() && dq.back() < x) dq.pop_back();
        dq.push_back(x);
        res.push_back(dq.front());
    }
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(keepDecreasing(vector<int>({1, 3, -1, -3, 5, 3, 6, 7})), vector<int>({7}));
    EXPECT_EQ(keepDecreasing(vector<int>({5, 4, 3})), vector<int>({5, 4, 3}));
    EXPECT_EQ(keepDecreasing(vector<int>({2, 2, 1})), vector<int>({2, 2, 1}));
    EXPECT_EQ(keepDecreasing(vector<int>({1, 2, 3})), vector<int>({3}));
    EXPECT_EQ(runningMax(vector<int>({1, 3, -1, -3, 5, 3, 6, 7})),
              vector<int>({1, 3, 3, 3, 5, 5, 6, 7}));
    EXPECT_EQ(runningMax(vector<int>({4, 4, 2})), vector<int>({4, 4, 4}));
    EXPECT_EQ(runningMax(vector<int>({-5})), vector<int>({-5}));
    CHECK_REPORT();
}
