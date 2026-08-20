// Exercise 347-2  --  a heap of pairs
//
// A priority_queue orders its elements with <, and pair already has one, so a heap
// of pairs needs no extra work:
//
// TIPS
//   priority_queue<pair<int, int>> pq;      max-heap; top() is the LARGEST pair
//   pq.push({3, 7});                        brace-init builds the pair
//   pq.top().first, pq.top().second
//   pq.pop(); pq.empty(); pq.size();
//   min-heap of pairs, all three template arguments spelled out:
//     priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
//
// "Largest pair" means: largest .first; if two pairs tie on .first, largest .second.
// That is why the standard move on a frequency problem is to store the pair as
// {count, value} and not {value, count} -- you want the heap to order by count.

#include "check.h"

// Task: push every pair into a max-heap of pairs, pop them all, and return the
// .second of each in the order they came out.
//   orderByFirstDesc({(1, 10), (5, 20), (3, 30)}) -> [20, 30, 10]
vector<int> orderByFirstDesc(const vector<pair<int, int>>& items) {
    // TODO: push all, then drain
    // >>>
    priority_queue<pair<int, int>> pq;
    for (const auto& p : items) pq.push(p);
    vector<int> out;
    while (!pq.empty()) {
        out.push_back(pq.top().second);
        pq.pop();
    }
    return out;
    // <<<
    // STUB: return {};
}

int main() {
    vector<pair<int, int>> a({{1, 10}, {5, 20}, {3, 30}});
    EXPECT_EQ(orderByFirstDesc(a), vector<int>({20, 30, 10}));

    vector<pair<int, int>> b({{2, 1}, {2, 9}, {2, 5}});
    EXPECT_EQ(orderByFirstDesc(b), vector<int>({9, 5, 1}));

    vector<pair<int, int>> c({{-1, 4}});
    EXPECT_EQ(orderByFirstDesc(c), vector<int>({4}));

    vector<pair<int, int>> d({});
    EXPECT_EQ(orderByFirstDesc(d), vector<int>({}));
    CHECK_REPORT();
}
