// 295. Find Median from Data Stream
// https://leetcode.com/problems/find-median-from-data-stream/
//
// This one is a class, not a single function, so there are three blanks: the two
// method bodies and the member declarations at the bottom. Fill all three, run
// `.\tools\run.ps1 295 solution`, then paste the whole `class MedianFinder { ... };`
// (not the main below) into LeetCode.

#include "check.h"

class MedianFinder {
public:
    MedianFinder() {}

    void addNum(int num) {
        // TODO: exercise 3, the four lines that restore the invariant
        // >>>
        lo.push(num);
        hi.push(lo.top());
        lo.pop();
        if (hi.size() > lo.size()) {
            lo.push(hi.top());
            hi.pop();
        }
        // <<<
        // STUB: pool.push_back(num);
    }

    double findMedian() {
        // TODO: with the invariant held, the answer is one top or the average of
        // two. Exercise 1 has the division you need.
        // >>>
        if (lo.size() > hi.size()) return lo.top();
        return (lo.top() + hi.top()) / 2.0;
        // <<<
        // STUB: return 0.0;
    }

private:
    // TODO: declare the two heaps. Exercise 3 gives both lines verbatim.
    // >>>
    priority_queue<int> lo;
    priority_queue<int, vector<int>, greater<int>> hi;
    // <<<
    // STUB: vector<int> pool;
};

int main() {
    MedianFinder mf;
    mf.addNum(1);
    EXPECT_EQ(mf.findMedian(), 1.0);
    mf.addNum(2);
    EXPECT_EQ(mf.findMedian(), 1.5);
    mf.addNum(3);
    EXPECT_EQ(mf.findMedian(), 2.0);

    MedianFinder other;
    other.addNum(6);
    other.addNum(10);
    other.addNum(2);
    other.addNum(6);
    EXPECT_EQ(other.findMedian(), 6.0);
    other.addNum(5);
    EXPECT_EQ(other.findMedian(), 6.0);
    other.addNum(0);
    EXPECT_EQ(other.findMedian(), 5.5);

    MedianFinder neg;
    neg.addNum(-1);
    neg.addNum(-2);
    EXPECT_EQ(neg.findMedian(), -1.5);
    neg.addNum(-3);
    EXPECT_EQ(neg.findMedian(), -2.0);
    CHECK_REPORT();
}
