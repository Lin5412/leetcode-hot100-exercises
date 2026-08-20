// Exercise 295-3  --  keep the two halves balanced while numbers arrive one by one
//
// Exercise 2 could sort first because it saw the whole vector. A stream does not
// give you that. The invariant has to be restored after every single insert:
//
//   (A) every element of lo <= every element of hi
//   (B) lo.size() == hi.size(), or lo.size() == hi.size() + 1
//
// The trick is to do it WITHOUT comparing the new value against anything. Three
// unconditional steps, then one conditional fix-up:
//
//   lo.push(x);                 // x lands in the small half, maybe wrongly
//   hi.push(lo.top());          // hand the largest of the small half over
//   lo.pop();                   // ... and remove it there
//   if (hi.size() > lo.size()) { lo.push(hi.top()); hi.pop(); }   // rebalance
//
// The first three lines force (A): whatever x was, the element that ends up in hi
// is the largest of lo + x, so nothing in lo can exceed anything in hi. They also
// shift one element from lo to hi, which the last line undoes when hi grew too big.
//
// TIPS
//   priority_queue<int> lo;                              max-heap
//   priority_queue<int, vector<int>, greater<int>> hi;   min-heap
//   lo.push(x);   lo.top();   lo.pop();   lo.size();
//   Comparing two .size() values is fine: both are the same unsigned type.

#include "check.h"

// Task: insert every number of nums in order, restoring the invariant each time.
// The reporting code below is written for you; only the body of the loop is yours.
// nums always holds at least two values.
//   insertAll({1, 2, 3}) -> [2, 1, 2, 3]      sizes 2 and 1, tops 2 and 3
//   insertAll({1, 2})    -> [1, 1, 1, 2]      sizes 1 and 1, tops 1 and 2
vector<int> insertAll(const vector<int>& nums) {
    priority_queue<int> lo;
    priority_queue<int, vector<int>, greater<int>> hi;
    for (int x : nums) {
        // TODO: the four lines above, in order
        // >>>
        lo.push(x);
        hi.push(lo.top());
        lo.pop();
        if (hi.size() > lo.size()) {
            lo.push(hi.top());
            hi.pop();
        }
        // <<<
        // STUB: lo.push(x);
    }
    vector<int> out;
    out.push_back((int)lo.size());
    out.push_back((int)hi.size());
    if (!lo.empty()) out.push_back(lo.top());
    if (!hi.empty()) out.push_back(hi.top());
    return out;
}

int main() {
    EXPECT_EQ(insertAll(vector<int>({1, 2, 3})), vector<int>({2, 1, 2, 3}));
    EXPECT_EQ(insertAll(vector<int>({1, 2})), vector<int>({1, 1, 1, 2}));
    EXPECT_EQ(insertAll(vector<int>({5, 4, 3, 2, 1})), vector<int>({3, 2, 3, 4}));
    EXPECT_EQ(insertAll(vector<int>({4, 1, 3, 2})), vector<int>({2, 2, 2, 3}));
    EXPECT_EQ(insertAll(vector<int>({-2, 9, 0, 4, 1, 7})),
              vector<int>({3, 3, 1, 4}));
    CHECK_REPORT();
}
