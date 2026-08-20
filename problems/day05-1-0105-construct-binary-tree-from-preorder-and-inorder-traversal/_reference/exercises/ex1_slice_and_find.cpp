// Exercise 105-1  --  cut a vector into pieces, and locate a value in it
//
// Both tasks are pure vector work, no tree in sight. They are the two tools
// problem #105 is built out of.
//
// TIPS
//   v.begin(), v.end()         iterators: begin points AT the first element,
//                              end points ONE PAST the last one
//   v.begin() + 3              the iterator three steps further along
//   vector<int> part(v.begin() + from, v.begin() + to);
//                              a NEW vector holding v[from], v[from+1], ...,
//                              v[to-1]. The range is half open: `to` is one
//                              past the last element you want, so the length
//                              is exactly to - from, and from == to gives an
//                              empty vector.
//   v.size()                   number of elements, type size_t (unsigned).
//                              Write `(int)v.size()` whenever you compare it
//                              against an int, or -Wall will warn.
//
// Nothing here needs <algorithm>. A plain for loop over the indices is a fine
// way to write task 2.
//
// The first function is called takeRange and not slice because <valarray>,
// pulled in by bits/stdc++.h, already defines std::slice. With
// `using namespace std;` a second slice makes every call ambiguous. Same
// reason the second one is indexOf and not find.

#include "check.h"

// Task 1: return the elements of v from index `from` up to but NOT including
// index `to`. Assume 0 <= from <= to <= v.size().
//   takeRange({1, 2, 3, 4, 5}, 1, 3)  ->  [2, 3]
//   takeRange({1, 2, 3, 4, 5}, 2, 5)  ->  [3, 4, 5]
//   takeRange({1, 2, 3, 4, 5}, 2, 2)  ->  []
vector<int> takeRange(const vector<int>& v, int from, int to) {
    // TODO: one line, using the two-iterator constructor above
    // >>>
    return vector<int>(v.begin() + from, v.begin() + to);
    // <<<
    // STUB: return {};
}

// Task 2: the index at which `target` sits in v, or -1 if it is not there.
// The values of v are all different, so there is at most one answer.
//   indexOf({9, 3, 15, 20, 7}, 3)   ->  1
//   indexOf({9, 3, 15, 20, 7}, 42)  ->  -1
int indexOf(const vector<int>& v, int target) {
    // TODO: scan the indices and return the first hit
    // >>>
    for (int i = 0; i < (int)v.size(); ++i) {
        if (v[i] == target) return i;
    }
    return -1;
    // <<<
    // STUB: return -2;
}

int main() {
    vector<int> v({1, 2, 3, 4, 5});
    EXPECT_EQ(takeRange(v, 1, 3), vector<int>({2, 3}));
    EXPECT_EQ(takeRange(v, 2, 5), vector<int>({3, 4, 5}));
    EXPECT_EQ(takeRange(v, 0, 5), vector<int>({1, 2, 3, 4, 5}));
    EXPECT_EQ(takeRange(v, 2, 2), vector<int>({}));
    vector<int> w({9, 3, 15, 20, 7});
    EXPECT_EQ(indexOf(w, 9), 0);
    EXPECT_EQ(indexOf(w, 3), 1);
    EXPECT_EQ(indexOf(w, 7), 4);
    EXPECT_EQ(indexOf(w, 42), -1);
    CHECK_REPORT();
}
