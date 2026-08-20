// Exercise 169-2  --  Boyer-Moore majority vote: one candidate, one counter
//
// The whole machine is two int variables and a single pass:
//
//   cand  = anything
//   votes = 0
//   for each x in nums:
//       if votes == 0:      cand = x; votes = 1      // the seat is empty, x takes it
//       else if x == cand:  ++votes                  // a supporter arrives
//       else:               --votes                  // an opponent arrives, pair them off
//   the answer is cand
//
// Why this works, in one sentence: every `--votes` quietly throws away one copy
// of cand together with one copy of some other value, and a value that occupies
// MORE than half the array can never be fully paired off -- the rest of the array
// is not large enough to cancel it. So the seat can only end up holding it.
//
// The counter is not "how many times cand appeared". It is only the size of the
// unpaired surplus. Do not try to read anything else out of it.
//
// TIPS
//   int cand = 0;                 declare BOTH variables with a type; a bare
//   int votes = 0;                `votes = 0;` declares nothing and will not compile
//   for (int x : nums) { ... }    range-for over the vector
//
// Every input below really does contain a majority element, which is what the
// statement guarantees. Exercise 3 is about what to do when it does not.

#include "check.h"

// Task: run the vote and return the surviving candidate.
//   voteWinner({3, 2, 3})             -> 3
//   voteWinner({2, 2, 1, 1, 1, 2, 2}) -> 2
int voteWinner(const vector<int>& nums) {
    // TODO: one candidate, one counter, one pass
    // >>>
    int cand = 0;
    int votes = 0;
    for (int x : nums) {
        if (votes == 0) {
            cand = x;
            votes = 1;
        } else if (x == cand) {
            ++votes;
        } else {
            --votes;
        }
    }
    return cand;
    // <<<
    // STUB: return 0;
}

int main() {
    EXPECT_EQ(voteWinner(vector<int>({3, 2, 3})), 3);
    EXPECT_EQ(voteWinner(vector<int>({2, 2, 1, 1, 1, 2, 2})), 2);
    EXPECT_EQ(voteWinner(vector<int>({1})), 1);
    EXPECT_EQ(voteWinner(vector<int>({5, 5, 5, 1, 2})), 5);
    EXPECT_EQ(voteWinner(vector<int>({6, 7, 7, 6, 6})), 6);
    EXPECT_EQ(voteWinner(vector<int>({4, 4, 4, 9, 9, 9, 9})), 9);
    CHECK_REPORT();
}
