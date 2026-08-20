// Exercise 283-1  --  a function that changes the caller's vector
//
// Everything so far returned a new container. This problem returns void: the
// only visible effect is that the caller's own vector came back different.
// That is what the & in the parameter buys you.
//
//   void f(vector<int> v)    v is a COPY. Writing to it changes nothing outside.
//   void f(vector<int>& v)   v IS the caller's vector, under another name.
//   void f(const vector<int>& v)   the caller's vector, read-only.
//
// A non-const reference parameter can only bind to a NAMED variable, never to
// a temporary: with `void f(vector<int>& v)`, the call f({1, 2, 3}) does not
// compile. Build the vector into a variable first, then pass the variable.
//
// TIPS
//   v[i] = x;             plain assignment through the reference
//   swap(v[i], v[j]);     <algorithm>, exchanges the two elements
//   v.size()              unsigned; write (int)v.size() before comparing to int
//   A void function needs no return statement at all.

#include "check.h"

// Task 1: double every element of the caller's vector, in place.
//   v = {1, 2, 3}  ->  v becomes {2, 4, 6}
void doubleAll(vector<int>& v) {
    // TODO: one loop, writing back through the reference
    // >>>
    for (int i = 0; i < (int)v.size(); ++i) v[i] = v[i] * 2;
    // <<<
    // STUB: (void)v;
}

// Task 2: exchange the elements at positions i and j.
//   v = {1, 2, 3}, i = 0, j = 2  ->  v becomes {3, 2, 1}
void swapPositions(vector<int>& v, int i, int j) {
    // TODO: one line
    // >>>
    swap(v[i], v[j]);
    // <<<
    // STUB: (void)v;
}

int main() {
    vector<int> a = {1, 2, 3};
    doubleAll(a);
    EXPECT_EQ(a, vector<int>({2, 4, 6}));

    vector<int> b = {-1, 0};
    doubleAll(b);
    EXPECT_EQ(b, vector<int>({-2, 0}));

    vector<int> c = {};
    doubleAll(c);
    EXPECT_EQ(c, vector<int>({}));

    vector<int> d = {1, 2, 3};
    swapPositions(d, 0, 2);
    EXPECT_EQ(d, vector<int>({3, 2, 1}));

    vector<int> e = {1, 2, 3};
    swapPositions(e, 1, 1);
    EXPECT_EQ(e, vector<int>({1, 2, 3}));
    CHECK_REPORT();
}
