// Exercise 189-4  --  rotate the honest way, using a second vector
//
// The statement's follow-up asks for O(1) extra space, but this version is a
// perfectly good answer first: build the rotated array in a fresh vector using
// the landing formula from exercise 3, then copy it back over the input. Having it
// working also gives you something to compare the in-place version against.
//
// TIPS
//   int n = (int)nums.size();
//   vector<int> res(n);          n slots, all value-initialised to 0
//   res[(i + k) % n] = nums[i];  exercise 3's formula, used as an assignment target
//   nums = res;                  vector assignment copies every element back into
//                                the caller's vector -- this is what makes the
//                                change visible outside the function
//
//   k may exceed n. (i + k) % n already handles that on its own, but reducing k
//   first with k %= n costs nothing and keeps the numbers small.

#include "check.h"

// Task: rotate nums right by k steps, in place from the caller's point of view.
//   {1, 2, 3, 4, 5, 6, 7}, k = 3 -> {5, 6, 7, 1, 2, 3, 4}
void rotateCopy(vector<int>& nums, int k) {
    // TODO: fill a temporary vector at the landing indices, then assign it back
    // >>>
    int n = (int)nums.size();
    k %= n;
    vector<int> res(n);
    for (int i = 0; i < n; ++i) {
        res[(i + k) % n] = nums[i];
    }
    nums = res;
    // <<<
}

int main() {
    vector<int> a = {1, 2, 3, 4, 5, 6, 7};
    rotateCopy(a, 3);
    EXPECT_EQ(a, vector<int>({5, 6, 7, 1, 2, 3, 4}));

    vector<int> b = {-1, -100, 3, 99};
    rotateCopy(b, 2);
    EXPECT_EQ(b, vector<int>({3, 99, -1, -100}));

    vector<int> c = {1, 2, 3};
    rotateCopy(c, 4);
    EXPECT_EQ(c, vector<int>({3, 1, 2}));

    vector<int> d = {7};
    rotateCopy(d, 3);
    EXPECT_EQ(d, vector<int>({7}));

    vector<int> e = {1, 2};
    rotateCopy(e, 0);
    EXPECT_EQ(e, vector<int>({1, 2}));
    CHECK_REPORT();
}
