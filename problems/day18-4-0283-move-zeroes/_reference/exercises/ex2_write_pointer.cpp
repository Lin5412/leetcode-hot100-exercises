// Exercise 283-2  --  two indices over one array: one reads, one writes
//
// The classic in-place compaction. One index reads every slot in turn; a
// second, slower index says where the next KEPT value goes. The write index
// never runs ahead of the read index, so an element is only ever copied
// backwards into a slot that has already been read.
//
//   int write = 0;
//   for (int read = 0; read < n; ++read)
//       if (keep v[read]):
//           v[write] = v[read];
//           ++write;
//
// At the end `write` is how many elements were kept, and v[0 .. write-1] holds
// them in their original relative order.
//
// Note what this does NOT do: it never clears the tail. Positions from `write`
// on still hold whatever they held before, which is why the expected results
// below look half-finished. Finishing them is exercise 3.
//
// TIPS
//   int write = 0;    write the type. A bare `write = 0;` is not a declaration,
//                     so the compiler goes looking for some other `write` and
//                     reports an error that has nothing to do with your intent.
//                     This is the single most frequent C++ mistake you make.
//   for (int read = 0; read < (int)v.size(); ++read) { ... }
//   v[write] = v[read];   and then   ++write;   -- both inside the if, and both
//                     ending in a semicolon.

#include "check.h"

// Task: move every non-zero element forward, keeping their relative order, and
// return how many there were. Touch nothing else.
//   v = {0, 1, 0, 3, 12}  ->  returns 3, and v becomes {1, 3, 12, 3, 12}
//                             (slots 0,1,2 written; slots 3,4 never touched)
//   v = {1, 2, 3}         ->  returns 3, and v stays {1, 2, 3}
//   v = {0}               ->  returns 0, and v stays {0}
int compactNonZero(vector<int>& v) {
    // TODO: the read / write loop above, keeping the non-zero values
    // >>>
    int write = 0;
    for (int read = 0; read < (int)v.size(); ++read) {
        if (v[read] != 0) {
            v[write] = v[read];
            ++write;
        }
    }
    return write;
    // <<<
    // STUB: return -1;
}

int main() {
    vector<int> a = {0, 1, 0, 3, 12};
    EXPECT_EQ(compactNonZero(a), 3);
    EXPECT_EQ(a, vector<int>({1, 3, 12, 3, 12}));

    vector<int> b = {1, 2, 3};
    EXPECT_EQ(compactNonZero(b), 3);
    EXPECT_EQ(b, vector<int>({1, 2, 3}));

    vector<int> c = {0};
    EXPECT_EQ(compactNonZero(c), 0);
    EXPECT_EQ(c, vector<int>({0}));

    vector<int> d = {0, 0, 7};
    EXPECT_EQ(compactNonZero(d), 1);
    EXPECT_EQ(d, vector<int>({7, 0, 7}));
    CHECK_REPORT();
}
