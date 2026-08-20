// Exercise 2-3  --  addition with a carry, on digits stored least-significant first
//
// 342 is stored as [2, 4, 3]: the ones digit comes first. That reversal is what
// makes the problem easy -- you add left to right, which is the direction the
// carry travels.
//
//   digit = total % 10;      what stays in this position
//   carry = total / 10;      what moves one position left (here always 0 or 1)
//
// TIPS
//   int i = 0, carry = 0;
//   while (i < (int)a.size() || i < (int)b.size() || carry != 0) { ... }
//   int total = carry;
//   if (i < (int)a.size()) total += a[i];
//   Cast size() to int, or compare it against a size_t; mixing signed and unsigned
//   in the same comparison is what -Wall complains about.
//
// The loop condition is the whole exercise. It must survive three situations:
// the two numbers have different lengths; both run out but a carry is still
// pending (99 + 1); and the result is longer than either input.

#include "check.h"

// Task: add two digit lists, least significant digit first, and return the sum
// in the same layout. Every digit of a and b is 0..9 and neither list is empty.
//   addDigits({2, 4, 3}, {5, 6, 4}) -> [7, 0, 8]      342 + 465 = 807
//   addDigits({9, 9}, {1})          -> [0, 0, 1]      99 + 1 = 100
vector<int> addDigits(const vector<int>& a, const vector<int>& b) {
    // TODO: one loop, one carry
    // >>>
    vector<int> out;
    int i = 0;
    int carry = 0;
    while (i < (int)a.size() || i < (int)b.size() || carry != 0) {
        int total = carry;
        if (i < (int)a.size()) total += a[i];
        if (i < (int)b.size()) total += b[i];
        out.push_back(total % 10);
        carry = total / 10;
        ++i;
    }
    return out;
    // <<<
    // STUB: return {};
}

int main() {
    vector<int> a1({2, 4, 3});
    vector<int> b1({5, 6, 4});
    EXPECT_EQ(addDigits(a1, b1), vector<int>({7, 0, 8}));

    vector<int> a2({9, 9});
    vector<int> b2({1});
    EXPECT_EQ(addDigits(a2, b2), vector<int>({0, 0, 1}));

    vector<int> a3({0});
    vector<int> b3({0});
    EXPECT_EQ(addDigits(a3, b3), vector<int>({0}));

    vector<int> a4({9, 9, 9, 9, 9, 9, 9});
    vector<int> b4({9, 9, 9, 9});
    EXPECT_EQ(addDigits(a4, b4), vector<int>({8, 9, 9, 9, 0, 0, 0, 1}));

    vector<int> a5({5});
    vector<int> b5({5});
    EXPECT_EQ(addDigits(a5, b5), vector<int>({0, 1}));
    CHECK_REPORT();
}
