// Exercise 322-2  --  "impossible" as a table value
//
// Problem 279 never had to represent an unreachable amount: 1 is a perfect
// square, so every n is buildable. Here {2} simply cannot make 3, so some cells
// of the table mean "no combination exists" and the transition has to survive
// reading one.
//
// The reflex answer, INT_MAX, is a trap. The transition writes best[i - c] + 1,
// and INT_MAX + 1 overflows to INT_MIN -- a hugely NEGATIVE number, which then
// wins every min() and quietly poisons the rest of the table. Signed overflow is
// also undefined behaviour, so the compiler is free to make it stranger still.
//
// Pick a sentinel that is finite and safely too large instead:
//
//     sentinel = amount + 1
//
// It is bigger than any real answer (the most coins you could ever need is
// `amount` of the 1-coin), it is unmistakable, and sentinel + 1 is still a small
// int. At the end, any cell still >= sentinel -- equivalently, > amount -- means
// impossible and is reported as -1.
//
// TIPS
//   for (int c : coins) { ... }
//   if (c > i) continue;                  a coin larger than i cannot be last
//   if (best[i - c] == sentinel) continue;    do not build on an impossible cell
//   res = min(res, best[i - c] + 1);
//   best[amount] > amount ? -1 : best[amount]
//       the ternary: condition ? value-if-true : value-if-false
//   Skipping the sentinel cells explicitly is optional once the sentinel is
//   amount + 1 (sentinel + 1 is still larger than every real answer), but doing
//   it makes the intent readable and costs nothing.

#include "check.h"

// Task 1: the value of cell i, given every earlier cell. `sentinel` marks the
// impossible ones, and is also what you return when no coin works.
//   coins = {1, 2, 5}, best = [0, 1, 1, 2, 2, 1, 2, 2, 3, 3, 2], sentinel = 12
//   cellFromCoins(11, coins, best, 12) -> 3      11 = 5 + 5 + 1
int cellFromCoins(int i, const vector<int>& coins, const vector<int>& best,
                  int sentinel) {
    // TODO: try every coin as the last one, ignoring impossible predecessors
    // >>>
    int res = sentinel;
    for (int c : coins) {
        if (c > i) continue;
        if (best[i - c] == sentinel) continue;
        res = min(res, best[i - c] + 1);
    }
    return res;
    // <<<
    // STUB: return 0;
}

// Task 2: turn the finished table into what the problem asks for.
//   finalAnswer({0, 1, 1, 2, 2, 1, 2, 2, 3, 3, 2, 3}, 11) -> 3
//   finalAnswer({0, 4, 4, 4}, 3)                          -> -1
int finalAnswer(const vector<int>& best, int amount) {
    // TODO: a cell larger than `amount` cannot be a real coin count
    // >>>
    if (best[amount] > amount) return -1;
    return best[amount];
    // <<<
    // STUB: return 1;
}

int main() {
    vector<int> coins = {1, 2, 5};
    vector<int> best11 = {0, 1, 1, 2, 2, 1, 2, 2, 3, 3, 2};
    EXPECT_EQ(cellFromCoins(11, coins, best11, 12), 3);
    EXPECT_EQ(cellFromCoins(5, coins, vector<int>({0, 1, 1, 2, 2}), 12), 1);

    // coins = {2}, amount = 3, sentinel = 4. Cell 1 is impossible, so cell 3,
    // whose only predecessor is cell 1, is impossible too.
    EXPECT_EQ(cellFromCoins(3, vector<int>({2}), vector<int>({0, 4, 1}), 4), 4);
    EXPECT_EQ(cellFromCoins(1, vector<int>({2}), vector<int>({0}), 4), 4);
    EXPECT_EQ(cellFromCoins(2, vector<int>({2}), vector<int>({0, 4}), 4), 1);

    // A coin far larger than the amount must simply be skipped, not indexed with.
    EXPECT_EQ(cellFromCoins(2, vector<int>({2147483647, 1}), vector<int>({0, 1}), 3), 2);

    EXPECT_EQ(finalAnswer(vector<int>({0, 1, 1, 2, 2, 1, 2, 2, 3, 3, 2, 3}), 11), 3);
    EXPECT_EQ(finalAnswer(vector<int>({0, 4, 4, 4}), 3), -1);
    EXPECT_EQ(finalAnswer(vector<int>({0}), 0), 0);
    CHECK_REPORT();
}
