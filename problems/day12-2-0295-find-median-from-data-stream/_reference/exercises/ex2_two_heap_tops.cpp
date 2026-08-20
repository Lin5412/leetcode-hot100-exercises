// Exercise 295-2  --  two heaps facing each other
//
// Cut a sorted list in half. Put the SMALL half in a max-heap called lo and the
// BIG half in a min-heap called hi:
//
//        1  2  3  4  5  6            lo = {1,2,3}   hi = {4,5,6}
//        \______/  \______/          lo.top() == 3  hi.top() == 4
//           lo        hi
//
// The two tops are exactly the two elements that sit next to the cut, which is
// where a median lives. That is the whole reason for using two heaps: each one
// keeps the element nearest the middle at the place you can reach in O(1).
//
// Split rule used here: with n elements, lo takes the first (n + 1) / 2 of them
// (so lo is the bigger half when n is odd) and hi takes the rest.
//
// TIPS
//   priority_queue<int> lo;                              max-heap, top() = largest
//   priority_queue<int, vector<int>, greater<int>> hi;   min-heap, top() = smallest
//   sort(v.begin(), v.end());
//   lo.push(x);   hi.push(x);   lo.top();   (int)lo.size();

#include "check.h"

// Task: fill lo with the small half of v and hi with the big half.
// The reporting code below is written for you; only the filling is yours.
// v always holds at least two values, so both heaps end up non-empty.
//   halveWithHeaps({4, 1, 3, 2}) -> [2, 2, 2, 3]      sizes 2 and 2, tops 2 and 3
//   halveWithHeaps({1, 2, 3})    -> [2, 1, 2, 3]      sizes 2 and 1, tops 2 and 3
vector<int> halveWithHeaps(vector<int> v) {
    priority_queue<int> lo;
    priority_queue<int, vector<int>, greater<int>> hi;
    // TODO: sort v, send the first (n + 1) / 2 values to lo and the rest to hi
    // >>>
    sort(v.begin(), v.end());
    int n = (int)v.size();
    int half = (n + 1) / 2;
    for (int i = 0; i < n; ++i) {
        if (i < half) lo.push(v[i]);
        else hi.push(v[i]);
    }
    // <<<
    // STUB: for (int x : v) lo.push(x);
    vector<int> out;
    out.push_back((int)lo.size());
    out.push_back((int)hi.size());
    if (!lo.empty()) out.push_back(lo.top());
    if (!hi.empty()) out.push_back(hi.top());
    return out;
}

int main() {
    EXPECT_EQ(halveWithHeaps(vector<int>({4, 1, 3, 2})), vector<int>({2, 2, 2, 3}));
    EXPECT_EQ(halveWithHeaps(vector<int>({1, 2, 3})), vector<int>({2, 1, 2, 3}));
    EXPECT_EQ(halveWithHeaps(vector<int>({8, 5})), vector<int>({1, 1, 5, 8}));
    EXPECT_EQ(halveWithHeaps(vector<int>({6, 6, 6, 6, 6})),
              vector<int>({3, 2, 6, 6}));
    EXPECT_EQ(halveWithHeaps(vector<int>({-2, 9, 0, 4, 1, 7})),
              vector<int>({3, 3, 1, 4}));
    CHECK_REPORT();
}
