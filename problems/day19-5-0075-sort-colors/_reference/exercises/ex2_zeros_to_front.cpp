// Exercise 75-2  --  push every 0 to the front with a left boundary
//
// One pointer marks a boundary, one walks. Invariant, held at all times:
//
//       everything at indices [0, low)  is a 0
//       everything at indices [low, i)  has been examined and is NOT a 0
//
// Walk i from left to right. If v[i] is a 0 it belongs on the left, so swap it
// down to the boundary and push the boundary one step right. Otherwise just
// move on. Both pointers only ever go forward, so this is a single O(n) pass.
//
// Why is it safe to do ++i right after the swap? Look at the invariant: v[low]
// is either the very slot i is standing on, or a slot i has already walked past,
// which therefore holds a non-zero. So the element handed back to position i is
// something already examined. Nothing is skipped. Remember this argument --
// exercise 3 is the case where it does NOT hold.
//
// The relative order of the non-zeros is destroyed by the swaps. That is fine
// here; the checks below only test the property, not a specific arrangement.
//
// TIPS
//   int n = (int)v.size();
//   int low = 0;
//   for (int i = 0; i < n; ++i) {
//       if (v[i] == 0) {
//           swap(v[i], v[low]);      <utility>, exchanges the two slots
//           ++low;
//       }
//   }

#include "check.h"

// Reports whether every 0 sits before every non-zero. Already written.
bool zerosFirst(const vector<int>& v) {
    bool seenOther = false;
    for (int x : v) {
        if (x == 0 && seenOther) return false;
        if (x != 0) seenOther = true;
    }
    return true;
}

// Task: return v rearranged so that all the 0s come first.
//   moveZerosToFront({1, 0, 2, 0, 1}) -> some arrangement starting 0, 0
vector<int> moveZerosToFront(vector<int> v) {
    // TODO: boundary `low` plus a walking index, swap when you meet a 0
    // >>>
    int n = (int)v.size();
    int low = 0;
    for (int i = 0; i < n; ++i) {
        if (v[i] == 0) {
            swap(v[i], v[low]);
            ++low;
        }
    }
    return v;
    // <<<
    // STUB: return v;
}

int main() {
    vector<int> r1 = moveZerosToFront(vector<int>({1, 0, 2, 0, 1}));
    EXPECT_TRUE(zerosFirst(r1));
    EXPECT_SET_EQ(r1, vector<int>({0, 0, 1, 1, 2}));

    vector<int> r2 = moveZerosToFront(vector<int>({2, 0, 2, 1, 1, 0}));
    EXPECT_TRUE(zerosFirst(r2));
    EXPECT_SET_EQ(r2, vector<int>({0, 0, 1, 1, 2, 2}));

    vector<int> r3 = moveZerosToFront(vector<int>({1, 1, 0}));
    EXPECT_TRUE(zerosFirst(r3));
    EXPECT_SET_EQ(r3, vector<int>({0, 1, 1}));

    vector<int> r4 = moveZerosToFront(vector<int>({0, 0, 0}));
    EXPECT_TRUE(zerosFirst(r4));

    vector<int> r5 = moveZerosToFront(vector<int>({2, 1}));
    EXPECT_TRUE(zerosFirst(r5));

    CHECK_REPORT();
}
