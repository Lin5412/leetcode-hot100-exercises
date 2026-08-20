// Exercise 121-1  --  the running minimum, i.e. "the lowest price so far"
//
// Same accumulator shape as exercise 55-1, mirrored. The point of this exercise is
// what the accumulator MEANS: after processing index i, `lowest` is the answer
// to "cheapest day among days 0..i", which is exactly the day you would have
// bought on if you were selling on day i.
//
// TIPS
//   int lowest = INT_MAX;              seed a minimum with the largest possible int
//   lowest = min(lowest, x);           <algorithm>'s min, assign the result back
//   for (int x : prices) { ... }       range-for over the vector
//   vector<int> out;  out.push_back(lowest);
//
// Naming: `lowest`, not `min` -- a local called `min` collides with std::min and
// the error message will point at the wrong line.

#include "check.h"

// Task: out[i] = the smallest value among prices[0..i].
//   prefixMin({7, 1, 5, 3, 6, 4}) -> {7, 1, 1, 1, 1, 1}
//   prefixMin({})                 -> {}
vector<int> prefixMin(const vector<int>& prices) {
    // TODO: one accumulator, push it after every update
    // >>>
    vector<int> out;
    int lowest = INT_MAX;
    for (int x : prices) {
        lowest = min(lowest, x);
        out.push_back(lowest);
    }
    return out;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(prefixMin(vector<int>({7, 1, 5, 3, 6, 4})),
              vector<int>({7, 1, 1, 1, 1, 1}));
    EXPECT_EQ(prefixMin(vector<int>({2, 4, 6})), vector<int>({2, 2, 2}));
    EXPECT_EQ(prefixMin(vector<int>({5})), vector<int>({5}));
    EXPECT_EQ(prefixMin(vector<int>({})), vector<int>({}));
    CHECK_REPORT();
}
