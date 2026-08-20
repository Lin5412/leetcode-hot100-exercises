// Exercise 347-3  --  a custom comparator for priority_queue
//
// When the built-in < is not the order you want, you supply your own. A lambda is
// the usual way, and it takes three lines that have to be copied exactly:
//
// TIPS
//   auto cmp = [](const pair<int, int>& a, const pair<int, int>& b) {
//       return a.second > b.second;
//   };
//   priority_queue<pair<int, int>, vector<pair<int, int>>, decltype(cmp)> pq(cmp);
//
//   * `auto cmp = ...;` -- a lambda has no name you can write down, so decltype(cmp)
//     is the only way to name its type as a template argument. Note the semicolon
//     after the closing brace: the lambda is an initialiser, not a function body.
//   * `pq(cmp)` -- in C++17 a lambda type has no default constructor, so the object
//     MUST be handed to the queue's constructor. Writing `pq;` does not compile.
//   * The direction everybody gets backwards: cmp(a, b) == true means "a sits BELOW
//     b", i.e. a comes out LATER. So `a.second > b.second` makes the SMALLEST
//     .second come out first -- exactly the same inversion as greater<int> turning
//     a max-heap into a min-heap.
//
// The same lambda works for sort(v.begin(), v.end(), cmp), where the meaning is the
// plain one instead ("a goes before b"). Only priority_queue inverts it.

#include "check.h"

// Task: pop the pairs in increasing order of .second, and return their .first
// values in that order. All .second values in the tests are distinct.
//   firstsBySecondAsc({(10, 3), (20, 1), (30, 2)}) -> [20, 30, 10]
vector<int> firstsBySecondAsc(const vector<pair<int, int>>& items) {
    // TODO: build the comparator, build the queue, push all, drain
    // >>>
    auto cmp = [](const pair<int, int>& a, const pair<int, int>& b) {
        return a.second > b.second;
    };
    priority_queue<pair<int, int>, vector<pair<int, int>>, decltype(cmp)> pq(cmp);
    for (const auto& p : items) pq.push(p);
    vector<int> out;
    while (!pq.empty()) {
        out.push_back(pq.top().first);
        pq.pop();
    }
    return out;
    // <<<
    // STUB: return {};
}

int main() {
    vector<pair<int, int>> a({{10, 3}, {20, 1}, {30, 2}});
    EXPECT_EQ(firstsBySecondAsc(a), vector<int>({20, 30, 10}));

    vector<pair<int, int>> b({{1, 9}, {2, -4}, {3, 0}, {4, 100}});
    EXPECT_EQ(firstsBySecondAsc(b), vector<int>({2, 3, 1, 4}));

    vector<pair<int, int>> c({{8, 8}});
    EXPECT_EQ(firstsBySecondAsc(c), vector<int>({8}));
    CHECK_REPORT();
}
