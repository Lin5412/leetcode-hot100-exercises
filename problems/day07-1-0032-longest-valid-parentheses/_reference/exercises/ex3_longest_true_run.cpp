// Exercise 32-3  --  the longest run of consecutive 1s
//
// Pure bookkeeping, and a pattern worth owning: keep a `run` counter that grows
// on a hit and resets to 0 on a miss, and a `best` that never decreases.
//
//     flag[i] == 1   ->  ++run;  if (run > best) best = run;
//     flag[i] == 0   ->  run = 0;
//
// It is also the smallest possible "DP over an array": `run` is exactly the
// state "length of the run ending at i", carried in one variable instead of an
// array. Exercise 4 writes the same idea out as a real table.
//
// Why this exercise belongs to this problem: the flags from exercise 2 mark exactly
// the characters that are part of some matched pair, and a valid substring is
// precisely a block of such characters lying next to each other. So the answer
// to the whole problem is the longest run of 1s in exercise 2's output. Convince
// yourself on ")()())" -> [0,1,1,1,1,0]: the run of four is "()()" .
//
// TIPS
//   int n = (int)flag.size();
//   Two int variables, no container, one pass.
//   An empty input gives 0, and so does an input of all zeros.

#include "check.h"

// Task: the length of the longest block of consecutive 1s.
//   longestRun([0, 1, 1, 1, 1, 0]) -> 4
//   longestRun([1, 1, 0, 1, 1])    -> 2
int longestRun(const vector<int>& flag) {
    // TODO: one running counter, one best-so-far
    // >>>
    int best = 0;
    int run = 0;
    for (int x : flag) {
        if (x == 1) {
            ++run;
            if (run > best) best = run;
        } else {
            run = 0;
        }
    }
    return best;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(longestRun({1}), 1);
    EXPECT_EQ(longestRun({0, 1, 1}), 2);
    EXPECT_EQ(longestRun({0, 1, 1, 1, 1, 0}), 4);
    EXPECT_EQ(longestRun({1, 1, 0, 1, 1}), 2);
    EXPECT_EQ(longestRun({1, 1, 1, 1}), 4);
    EXPECT_EQ(longestRun({0, 0}), 0);
    EXPECT_EQ(longestRun({1, 0, 1, 1, 0, 1, 1, 1}), 3);
    EXPECT_EQ(longestRun({}), 0);
    CHECK_REPORT();
}
