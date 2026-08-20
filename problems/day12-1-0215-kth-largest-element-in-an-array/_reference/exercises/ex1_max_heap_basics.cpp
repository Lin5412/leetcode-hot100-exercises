// Exercise 215-1  --  priority_queue as a max-heap
//
// You already know what a heap is from CS225. This exercise is only about the STL
// spelling of the operations you know.
//
// TIPS
//   priority_queue<int> pq;                MAX-heap: top() is the LARGEST element
//   pq.push(x);                            insert, O(log n)
//   pq.top()                               read the largest, does NOT remove it
//   pq.pop();                              remove the largest, RETURNS NOTHING (void)
//   pq.size(), pq.empty()
//   priority_queue<int> pq(v.begin(), v.end());   build from a whole vector at once
//
// The two things that catch everybody:
//   * pop() returns void. To take the largest out you must read top() first and
//     pop() after:   int best = pq.top(); pq.pop();
//   * top() on an empty heap is undefined behaviour, not an exception. Guard every
//     loop with !pq.empty().
//
// There is no way to iterate a priority_queue and no way to erase from the middle.
// If you need that, a heap is the wrong container.

#include "check.h"

// Task 1: return every element of v, largest first.
//   drainDescending({3, 1, 2}) -> [3, 2, 1]
//   drainDescending({})        -> []
vector<int> drainDescending(const vector<int>& v) {
    // TODO: push everything in, then pop everything out
    // >>>
    priority_queue<int> pq(v.begin(), v.end());
    vector<int> out;
    while (!pq.empty()) {
        out.push_back(pq.top());
        pq.pop();
    }
    return out;
    // <<<
    // STUB: return {};
}

// Task 2: the three largest elements, largest first. Fewer than three elements
// must give back whatever there is instead of crashing.
//   topThree({5, 1, 9, 7})  -> [9, 7, 5]
//   topThree({4, 8})        -> [8, 4]
vector<int> topThree(const vector<int>& v) {
    // TODO: pop at most three times, and stop early if the heap runs out
    // >>>
    priority_queue<int> pq(v.begin(), v.end());
    vector<int> out;
    while (!pq.empty() && out.size() < 3) {
        out.push_back(pq.top());
        pq.pop();
    }
    return out;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(drainDescending(vector<int>({3, 1, 2})), vector<int>({3, 2, 1}));
    EXPECT_EQ(drainDescending(vector<int>({5, 5, 2})), vector<int>({5, 5, 2}));
    EXPECT_EQ(drainDescending(vector<int>({})), vector<int>({}));

    EXPECT_EQ(topThree(vector<int>({5, 1, 9, 7})), vector<int>({9, 7, 5}));
    EXPECT_EQ(topThree(vector<int>({4, 8})), vector<int>({8, 4}));
    EXPECT_EQ(topThree(vector<int>({-2, -9, -4, -1})), vector<int>({-1, -2, -4}));
    CHECK_REPORT();
}
