// Exercise 136-1  --  XOR, and the two identities this problem lives on
//
// `^` is bitwise exclusive or. Bit by bit: 1 where the two bits DIFFER, 0 where
// they agree.
//
//       6 ^ 3   ->   110 ^ 011   ->   101   ->   5
//
// In C++ `^` is NOT exponentiation. There is no power operator at all; 2 to the
// n is written `1 << n` for integers, or `pow(2, n)` if you want a double.
//
// The three identities:
//
//       a ^ a == 0        anything cancels itself out
//       a ^ 0 == a        0 is the neutral element
//       a ^ b == b ^ a    and (a ^ b) ^ c == a ^ (b ^ c)   -- order is irrelevant
//
// Put together: XOR a pile of numbers in ANY order and every value occurring an
// even number of times annihilates itself, leaving only what occurs an odd
// number of times. No sorting, no hash set, no extra memory.
//
// The second task is the same identities read backwards: since a ^ b ^ a == b,
// XOR is its own inverse. XOR-ing by the same value twice returns the original.
//
// TIPS
//   int acc = 0;
//   for (int x : v) acc ^= x;      ^= is to ^ what += is to +
//   return acc;
//   Precedence trap: `^` binds LOOSER than `==`, so `a ^ b == 0` actually
//   parses as `a ^ (b == 0)`. Parenthesise whenever the two appear together:
//   `(a ^ b) == 0`.

#include "check.h"

// Task 1: XOR of every element. An empty vector gives 0.
//   xorAll({4, 1, 2, 1, 2}) -> 4
//   xorAll({3, 5})          -> 6
int xorAll(const vector<int>& v) {
    // TODO: accumulate with ^=
    // >>>
    int acc = 0;
    for (int x : v) acc ^= x;
    return acc;
    // <<<
    // STUB: return 0;
}

// Task 2: `mixed` is a ^ b for two unknown numbers, and `known` is one of them.
// Return the other one.
//   recover(6, 3) -> 5      because 3 ^ 5 == 6
int recover(int mixed, int known) {
    // TODO: one operator, no loop
    // >>>
    return mixed ^ known;
    // <<<
    // STUB: return 0;
}

int main() {
    EXPECT_EQ(xorAll(vector<int>({4, 1, 2, 1, 2})), 4);
    EXPECT_EQ(xorAll(vector<int>({2, 2, 1})), 1);
    EXPECT_EQ(xorAll(vector<int>({3, 5})), 6);
    EXPECT_EQ(xorAll(vector<int>({7})), 7);
    EXPECT_EQ(xorAll(vector<int>({9, 9})), 0);
    EXPECT_EQ(xorAll(vector<int>({})), 0);

    EXPECT_EQ(recover(6, 3), 5);
    EXPECT_EQ(recover(6, 5), 3);
    EXPECT_EQ(recover(0, 9), 9);
    EXPECT_EQ(recover(9, 0), 9);
    CHECK_REPORT();
}
