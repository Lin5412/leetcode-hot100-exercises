// Exercise 416-2  --  the 0/1 knapsack state, and one item's worth of transition
//
// STATE (say the sentence out loud before writing code):
//
//     reach[j] == true  means  "some subset of the items seen SO FAR adds up to
//                               exactly j"
//
// The table is one dimensional over the sum j, and it gets rewritten once per
// item. Before any item is seen only j = 0 is reachable (the empty subset), so
// the starting row is reach[0] = true and everything else false.
//
// TRANSITION, for one new item x. Each j has exactly two ways to be reachable
// after x is offered:
//   - it was already reachable without x            -> prev[j]
//   - it becomes reachable by taking x now          -> j >= x && prev[j - x]
// so
//     next[j] = prev[j] || (j >= x && prev[j - x])
//
// The "0/1" in 0/1 knapsack is exactly this: the right-hand side reads prev,
// the row BEFORE x existed, so x can be taken at most once. (#322 coin change
// let you reuse a coin any number of times; that is the same table read from the
// row where x already lives. Exercise 3 makes the difference concrete.)
//
// TIPS
//   int target = (int)prev.size() - 1;      the row covers sums 0..target
//   vector<bool> next(prev.size(), false);
//       vector<bool> is a normal vector as far as you are concerned here:
//       next[j] = true; and if (next[j]) both work.
//   for (int j = 0; j <= target; ++j) { ... }
//   next[j] = prev[j] || (j >= item && prev[j - item]);
//   return next;

#include "check.h"

// Task: given the row for the items seen so far, return the row after one more
// item of size `item` is offered. The row covers sums 0 .. prev.size()-1.
//   prev = [1,0,0,0,0,0] (only 0 reachable), item = 2  ->  [1,0,1,0,0,0]
//   prev = [1,0,1,0,0,0],                    item = 3  ->  [1,0,1,1,0,1]
vector<bool> addItem(const vector<bool>& prev, int item) {
    // TODO: fill a fresh row from prev with the transition above
    // >>>
    int target = (int)prev.size() - 1;
    vector<bool> next(prev.size(), false);
    for (int j = 0; j <= target; ++j) {
        next[j] = prev[j] || (j >= item && prev[j - item]);
    }
    return next;
    // <<<
    // STUB: return prev;
}

int main() {
    vector<bool> start(6, false);
    start[0] = true;

    vector<bool> after2 = addItem(start, 2);
    vector<bool> want2 = {true, false, true, false, false, false};
    EXPECT_EQ(after2, want2);

    vector<bool> after23 = addItem(want2, 3);
    vector<bool> want23 = {true, false, true, true, false, true};
    EXPECT_EQ(after23, want23);

    // The same item offered a second time is a different item, so 2 + 2 = 4
    // becomes reachable -- but only because it is a NEW row, not a reuse.
    vector<bool> after232 = addItem(want23, 2);
    vector<bool> want232 = {true, false, true, true, true, true};
    EXPECT_EQ(after232, want232);

    // An item larger than the target changes nothing.
    vector<bool> afterBig = addItem(start, 7);
    EXPECT_EQ(afterBig, start);

    // An item equal to the target is reachable in one step.
    vector<bool> after5 = addItem(start, 5);
    vector<bool> want5 = {true, false, false, false, false, true};
    EXPECT_EQ(after5, want5);
    CHECK_REPORT();
}
