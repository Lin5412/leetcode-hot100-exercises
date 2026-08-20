// Exercise 416-3  --  one row instead of two, and why the loop runs backwards
//
// Exercise 2 built a fresh row from the previous one. Keeping both rows is honest
// but wasteful: the standard 0/1 knapsack keeps ONE row and updates it in place,
// once per item. That works only if the loop over j runs DOWNWARDS:
//
//     for (int j = target; j >= item; --j)
//         if (can[j - item]) can[j] = true;
//
// Why downwards: can[j] wants to read can[j - item] as it was BEFORE this item
// existed. j - item is a smaller index, and going downwards means the smaller
// indices have not been touched yet in this pass -- they still hold the old row.
// Go upwards and can[j - item] may already have been switched on by this very
// same item, which silently lets you take the item twice.
//
// Concretely with can = [1,0,0,0,0] and item = 2:
//   downwards -> [1,0,1,0,0]        2 is reachable
//   upwards   -> [1,0,1,0,1]        4 "reachable" by using the single 2 twice
// The upward version is not a bug in general, it is the UNBOUNDED knapsack
// (#322 coin change, where each coin may be reused). Same three lines, one
// loop direction apart. Know which one you are writing.
//
// TIPS
//   int target = (int)can.size() - 1;
//   for (int j = target; j >= item; --j) { ... }
//       j must be int, not size_t: a size_t counter never goes below 0 and the
//       loop would never end.
//   if (can[j - item]) can[j] = true;
//   The parameter below is taken BY VALUE so the exercise can compare the returned
//   row; inside the real solution the same loop runs directly on the one row you
//   keep across all items.

#include "check.h"

// Task: update the reachable-sums row in place for one item, then return it.
//   applyItem([1,0,0,0,0], 2) -> [1,0,1,0,0]
//   applyItem([1,0,1,0,0], 3) -> [1,0,1,1,0]
vector<bool> applyItem(vector<bool> can, int item) {
    // TODO: one downward pass over j
    // >>>
    int target = (int)can.size() - 1;
    for (int j = target; j >= item; --j) {
        if (can[j - item]) can[j] = true;
    }
    return can;
    // <<<
    // STUB: return can;
}

int main() {
    vector<bool> start = {true, false, false, false, false};

    // The case that separates the two loop directions.
    vector<bool> after2 = applyItem(start, 2);
    vector<bool> want2 = {true, false, true, false, false};
    EXPECT_EQ(after2, want2);

    vector<bool> after3 = applyItem(want2, 3);
    vector<bool> want3 = {true, false, true, true, false};
    EXPECT_EQ(after3, want3);

    vector<bool> after1 = applyItem(want3, 1);
    vector<bool> want1 = {true, true, true, true, true};
    EXPECT_EQ(after1, want1);

    // Item bigger than the target: the loop body never runs.
    vector<bool> afterBig = applyItem(start, 9);
    EXPECT_EQ(afterBig, start);

    // Two calls are two separate items, so 2 + 2 = 4 does become reachable.
    // Compare with the first check: one call can never reach 4.
    vector<bool> twice = applyItem(applyItem(start, 2), 2);
    vector<bool> wantTwice = {true, false, true, false, true};
    EXPECT_EQ(twice, wantTwice);
    CHECK_REPORT();
}
