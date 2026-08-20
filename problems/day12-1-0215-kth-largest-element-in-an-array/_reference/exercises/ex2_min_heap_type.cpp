// Exercise 215-2  --  the min-heap type
//
// priority_queue takes three template arguments:
//
//   priority_queue<T, Container, Compare>
//
// and the defaults are <T, vector<T>, less<T>>, which give a MAX-heap. To get a
// min-heap you have to spell out all three, because Compare is the last one:
//
// TIPS
//   priority_queue<int, vector<int>, greater<int>> pq;   MIN-heap: top() is SMALLEST
//   pq.push(x); pq.top(); pq.pop(); pq.size(); pq.empty();   same as before
//
// greater<int> is a functor from <functional> (already included). Memorise the
// one line; you will write it on every heap problem from here on.

#include "check.h"

// Task: the k smallest elements of v, smallest first. If v has fewer than k
// elements, return all of them.
//   smallestK({5, 1, 9, 7}, 2) -> [1, 5]
//   smallestK({3}, 4)          -> [3]
vector<int> smallestK(const vector<int>& v, int k) {
    // TODO: a min-heap of everything, popped at most k times
    // >>>
    priority_queue<int, vector<int>, greater<int>> pq(v.begin(), v.end());
    vector<int> out;
    while (!pq.empty() && (int)out.size() < k) {
        out.push_back(pq.top());
        pq.pop();
    }
    return out;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(smallestK(vector<int>({5, 1, 9, 7}), 2), vector<int>({1, 5}));
    EXPECT_EQ(smallestK(vector<int>({5, 1, 9, 7}), 4), vector<int>({1, 5, 7, 9}));
    EXPECT_EQ(smallestK(vector<int>({3}), 4), vector<int>({3}));
    EXPECT_EQ(smallestK(vector<int>({2, 2, 1}), 2), vector<int>({1, 2}));
    EXPECT_EQ(smallestK(vector<int>({4, 5}), 0), vector<int>({}));
    CHECK_REPORT();
}
