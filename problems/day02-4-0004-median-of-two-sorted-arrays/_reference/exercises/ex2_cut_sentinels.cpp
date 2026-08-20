// Exercise 4-2  --  describing a cut, and the two values on each side of it
//
// The fast solution never merges anything. It only decides WHERE to cut.
//
// Cut array a after its first i elements and array b after its first j
// elements. Together the two left pieces form a candidate "left half" of the
// merged array:
//
//     a:  a[0] .. a[i-1] | a[i] .. a[m-1]
//     b:  b[0] .. b[j-1] | b[j] .. b[n-1]
//
// The cut is CORRECT when everything on the left is <= everything on the right.
// Inside one array that already holds, so only the two cross conditions matter:
//
//     a[i-1] <= b[j]   and   b[j-1] <= a[i]
//
// Four values, and each of them can fall off the end: i may be 0 (nothing on
// a's left) or m (nothing on a's right). Instead of special-casing every
// combination, pretend the arrays are padded with -infinity on the left and
// +infinity on the right. Then the two conditions are always well formed.
//
// TIPS
//   INT_MIN and INT_MAX are the smallest and largest int; they come from
//   <climits>, already included for you. They are the standard stand-in for
//   -infinity / +infinity when the values are ints.
//   The ternary operator picks between two values:
//       return (i == 0) ? INT_MIN : v[i - 1];
//   Compare i against a size() with a cast, since size() is unsigned:
//       return (i == (int)v.size()) ? INT_MAX : v[i];
//   Task 3 is one line built from tasks 1 and 2, joined with &&. Call your own
//   functions, do not re-derive the four values.
//   Check the polarity of task 3 before you go hunting for a logic error: all
//   assertions failing with exactly the opposite value means the return is negated.

#include "check.h"

// Task 1: the largest value on the LEFT of a cut placed after i elements,
// or INT_MIN when the left side is empty.
//   leftMax({1, 3, 5}, 2) -> 3
//   leftMax({1, 3, 5}, 0) -> INT_MIN
int leftMax(const vector<int>& v, int i) {
    // TODO: one ternary
    // >>>
    return (i == 0) ? INT_MIN : v[i - 1];
    // <<<
    // STUB: return 0;
}

// Task 2: the smallest value on the RIGHT of that same cut,
// or INT_MAX when the right side is empty.
//   rightMin({1, 3, 5}, 2) -> 5
//   rightMin({1, 3, 5}, 3) -> INT_MAX
int rightMin(const vector<int>& v, int i) {
    // TODO: one ternary
    // >>>
    return (i == (int)v.size()) ? INT_MAX : v[i];
    // <<<
    // STUB: return 0;
}

// Task 3: is the pair of cuts (i in a, j in b) correct, i.e. is every value on
// the left side <= every value on the right side?
//   isValidCut({1, 3}, {2}, 1, 1) -> true     left {1, 2}, right {3}
//   isValidCut({1, 3}, {2}, 2, 0) -> false    left {1, 3}, right {2}: 3 > 2
bool isValidCut(const vector<int>& a, const vector<int>& b, int i, int j) {
    // TODO: the two cross conditions, joined with &&
    // >>>
    return leftMax(a, i) <= rightMin(b, j) && leftMax(b, j) <= rightMin(a, i);
    // <<<
    // STUB: return false;
}

int main() {
    vector<int> v = {1, 3, 5};
    EXPECT_EQ(leftMax(v, 0), INT_MIN);
    EXPECT_EQ(leftMax(v, 1), 1);
    EXPECT_EQ(leftMax(v, 2), 3);
    EXPECT_EQ(leftMax(v, 3), 5);
    EXPECT_EQ(rightMin(v, 0), 1);
    EXPECT_EQ(rightMin(v, 2), 5);
    EXPECT_EQ(rightMin(v, 3), INT_MAX);
    EXPECT_EQ(leftMax(vector<int>({}), 0), INT_MIN);
    EXPECT_EQ(rightMin(vector<int>({}), 0), INT_MAX);
    vector<int> a = {1, 3};
    vector<int> b = {2};
    EXPECT_TRUE(isValidCut(a, b, 1, 1));
    EXPECT_FALSE(isValidCut(a, b, 2, 0));
    EXPECT_FALSE(isValidCut(a, b, 0, 1));
    EXPECT_TRUE(isValidCut(a, b, 2, 1));
    EXPECT_TRUE(isValidCut(a, vector<int>({}), 2, 0));
    CHECK_REPORT();
}
