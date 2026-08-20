// Exercise 189-1  --  reverse a vector in place, by hand
//
// "In place" means the function returns void and edits the caller's vector.
// The parameter must be `vector<int>& v` (a reference). Writing `vector<int> v`
// compiles just as happily and then silently does nothing to the caller -- that
// is the classic way to fail this whole problem.
//
// TIPS
//   int i = 0;
//   int j = (int)v.size() - 1;    cast BEFORE subtracting: size() is unsigned, so on
//                                 an empty vector 0 - 1 is a huge positive number
//   while (i < j) { ... ++i; --j; }
//   swap(v[i], v[j]);             exchanges the two elements
//
//   `reverse(v.begin(), v.end());` from <algorithm> does all of this in one line.
//   Write the loop by hand once here so you know what it does; you are free to use
//   the library version afterwards.

#include "check.h"

// Task: reverse v in place.
//   {1, 2, 3, 4} -> {4, 3, 2, 1}
//   {}           -> {}          (must not crash)
void reverseAll(vector<int>& v) {
    // TODO: two indices walking towards each other, swapping as they go
    // >>>
    int i = 0;
    int j = (int)v.size() - 1;
    while (i < j) {
        swap(v[i], v[j]);
        ++i;
        --j;
    }
    // <<<
}

int main() {
    vector<int> a = {1, 2, 3, 4};
    reverseAll(a);
    EXPECT_EQ(a, vector<int>({4, 3, 2, 1}));

    vector<int> b = {1, 2, 3};
    reverseAll(b);
    EXPECT_EQ(b, vector<int>({3, 2, 1}));

    vector<int> c = {9};
    reverseAll(c);
    EXPECT_EQ(c, vector<int>({9}));

    vector<int> none;
    reverseAll(none);
    EXPECT_EQ(none, vector<int>({}));
    CHECK_REPORT();
}
