// Exercise 239-1  --  deque, the double-ended queue
//
// You built one by hand in CS225. This exercise is only about the STL names.
//
// TIPS
//   deque<int> dq;              an empty deque (check.h already includes it)
//   dq.push_back(x);            append at the back
//   dq.push_front(x);           insert at the front
//   dq.pop_back();              remove the back element   -- returns nothing
//   dq.pop_front();             remove the front element  -- returns nothing
//   dq.back()                   read the back element     -- does NOT remove it
//   dq.front()                  read the front element    -- does NOT remove it
//   dq.empty(), dq.size()       emptiness / size
//   dq[i]                       random access, dq[0] is the front element
//   vector<int>(dq.begin(), dq.end())   copy the whole deque out, front first
//
// Two things bite people:
//   - pop_back / pop_front return void, exactly like stack::pop. Reading and
//     removing takes two statements: int x = dq.front(); dq.pop_front();
//   - front(), back(), pop_front(), pop_back() on an EMPTY deque are undefined
//     behaviour, not an exception. Guard every one of them with !dq.empty().

#include "check.h"

// Task 1: push v[0] at the back, v[1] at the front, v[2] at the back, and so on,
// alternating. Return the deque contents, front first.
//   alternate({1, 2, 3, 4, 5}) -> [4, 2, 1, 3, 5]
//   alternate({7})             -> [7]
vector<int> alternate(const vector<int>& v) {
    // TODO: alternate push_back / push_front, then copy the deque into a vector
    // >>>
    deque<int> dq;
    for (size_t i = 0; i < v.size(); ++i) {
        if (i % 2 == 0) {
            dq.push_back(v[i]);
        } else {
            dq.push_front(v[i]);
        }
    }
    return vector<int>(dq.begin(), dq.end());
    // <<<
    // STUB: return {};
}

// Task 2: drop `fromFront` elements off the front and `fromBack` off the back,
// then return what is left. Dropping more than there is must leave an empty
// deque, not crash.
//   trim({1, 2, 3, 4, 5}, 1, 2) -> [2, 3]
//   trim({1, 2}, 3, 1)          -> []
vector<int> trim(const vector<int>& v, int fromFront, int fromBack) {
    // TODO: pop_front / pop_back the right number of times, guarding on empty()
    // >>>
    deque<int> dq(v.begin(), v.end());
    for (int i = 0; i < fromFront && !dq.empty(); ++i) dq.pop_front();
    for (int i = 0; i < fromBack && !dq.empty(); ++i) dq.pop_back();
    return vector<int>(dq.begin(), dq.end());
    // <<<
    // STUB: return v;
}

int main() {
    EXPECT_EQ(alternate(vector<int>({1, 2, 3, 4, 5})), vector<int>({4, 2, 1, 3, 5}));
    EXPECT_EQ(alternate(vector<int>({7})), vector<int>({7}));
    EXPECT_EQ(alternate(vector<int>({1, 2})), vector<int>({2, 1}));
    EXPECT_EQ(trim(vector<int>({1, 2, 3, 4, 5}), 1, 2), vector<int>({2, 3}));
    EXPECT_EQ(trim(vector<int>({1, 2, 3, 4, 5}), 0, 0), vector<int>({1, 2, 3, 4, 5}));
    EXPECT_EQ(trim(vector<int>({1, 2}), 3, 1), vector<int>({}));
    CHECK_REPORT();
}
