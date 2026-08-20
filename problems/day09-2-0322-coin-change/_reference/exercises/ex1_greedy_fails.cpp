// Exercise 322-1  --  writing the wrong algorithm on purpose
//
// The obvious idea for making change is greed: take the largest coin that still
// fits, as often as it fits, then move down. It is what a cashier does, and with
// real-world denominations it happens to be optimal, which is why it feels safe.
//
// It is not. With coins {1, 3, 4} and amount 6, greed takes 4, then cannot use 3,
// so it finishes with 4 + 1 + 1 = three coins. The right answer is 3 + 3 = two.
// The first choice was locally the best and globally wrong, and no amount of
// patching the greedy rule fixes that -- the only repair is to consider every
// first choice, which is what the DP does.
//
// Write it, watch the last assertion print the wrong number, and you will not be
// tempted to submit a greedy solution to this problem.
//
// TIPS
//   sort(coins.begin(), coins.end());        ascending, in place, from <algorithm>
//       `coins` is taken BY VALUE here, so sorting it does not disturb the caller
//   for (int i = (int)coins.size() - 1; i >= 0; --i)      walk it downwards
//   int c = coins[i];
//   used += amount / c;         how many of this coin fit
//   amount %= c;                what is left after taking them
//   if (amount > 0) return -1;  greed ran out of coins with a remainder
//   Cast size() to int before subtracting 1: size() is unsigned, and an unsigned
//   0 - 1 is a huge positive number, so the loop would run off the end.

#include "check.h"

// Task: the greedy coin count -- largest coin first, as many as fit -- or -1
// when a remainder survives. This is NOT the answer to the problem.
//   greedyCoins({1, 2, 5}, 11) -> 3     5 + 5 + 1, and here greed is right
//   greedyCoins({1, 3, 4}, 6)  -> 3     4 + 1 + 1, and here greed is wrong
int greedyCoins(vector<int> coins, int amount) {
    // TODO: sort, then spend the largest coin that fits, over and over
    // >>>
    sort(coins.begin(), coins.end());
    int used = 0;
    for (int i = (int)coins.size() - 1; i >= 0; --i) {
        int c = coins[i];
        used += amount / c;
        amount %= c;
    }
    if (amount > 0) return -1;
    return used;
    // <<<
    // STUB: return 0;
}

int main() {
    EXPECT_EQ(greedyCoins(vector<int>({1, 2, 5}), 11), 3);
    EXPECT_EQ(greedyCoins(vector<int>({2}), 3), -1);
    EXPECT_EQ(greedyCoins(vector<int>({5, 1, 2}), 7), 2);
    EXPECT_EQ(greedyCoins(vector<int>({1}), 0), 0);
    EXPECT_EQ(greedyCoins(vector<int>({2}), 4), 2);

    // The point of the exercise: greed says 3, the true answer is 2 (3 + 3).
    EXPECT_EQ(greedyCoins(vector<int>({1, 3, 4}), 6), 3);

    // And greed can even report "impossible" for an amount that is possible:
    // 6 = 3 + 3, but after taking the 4 there is a 2 left and no coin fits.
    EXPECT_EQ(greedyCoins(vector<int>({3, 4}), 6), -1);
    CHECK_REPORT();
}
