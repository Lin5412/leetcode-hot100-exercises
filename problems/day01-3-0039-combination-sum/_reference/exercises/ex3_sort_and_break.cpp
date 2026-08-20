// Exercise 39-3  --  sort first, then `break` instead of `continue`
//
// TIPS
//   sort(v.begin(), v.end());     ascending sort, from <algorithm>
//   sort takes the range [begin, end), not the container. This is the single
//   most used line in the whole Hot 100 and it is worth memorising as is.
//
//   Once a range is sorted, "this element is already too big" implies "so is
//   every element after it". A `continue` would keep scanning them for nothing;
//   `break` leaves the loop at once. In problem 39 that turns the search from
//   hopeless into instant.
//
//   Careful: sort modifies its argument. Taking the vector BY VALUE, as this
//   exercise does, gives you a private copy to sort.

#include "check.h"

// Task: how many elements of c are <= limit? Sort first and stop the scan at
// the first element that is too big.
//   countAtMost({7, 2, 6, 3}, 5) -> 2      (2 and 3)
//   countAtMost({9}, 1)          -> 0
int countAtMost(vector<int> c, int limit) {
    // TODO: sort, then scan and break
    // >>>
    sort(c.begin(), c.end());
    int cnt = 0;
    for (int x : c) {
        if (x > limit) break;
        ++cnt;
    }
    return cnt;
    // <<<
    // STUB: return -1;
}

// Task 2: the same idea one step closer to problem 39. Walking the sorted
// candidates from index `start`, return the index of the first candidate that
// exceeds `remain`, i.e. where the loop should break. Return c.size() if none does.
//   breakPoint({2, 3, 6, 7}, 0, 5) -> 2
//   breakPoint({2, 3, 6, 7}, 2, 5) -> 2
//   breakPoint({2, 3}, 0, 100)     -> 2
int breakPoint(const vector<int>& c, int start, int remain) {
    // TODO: scan from start, return the first index whose value exceeds remain
    // >>>
    for (int i = start; i < (int)c.size(); ++i) {
        if (c[i] > remain) return i;
    }
    return (int)c.size();
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(countAtMost(vector<int>({7, 2, 6, 3}), 5), 2);
    EXPECT_EQ(countAtMost(vector<int>({9}), 1), 0);
    EXPECT_EQ(countAtMost(vector<int>({1, 1, 1}), 1), 3);
    EXPECT_EQ(breakPoint(vector<int>({2, 3, 6, 7}), 0, 5), 2);
    EXPECT_EQ(breakPoint(vector<int>({2, 3, 6, 7}), 2, 5), 2);
    EXPECT_EQ(breakPoint(vector<int>({2, 3}), 0, 100), 2);
    CHECK_REPORT();
}
