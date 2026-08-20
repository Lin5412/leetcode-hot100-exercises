// Exercise 4-1  --  the obvious O(m + n) answer, written out
//
// Before chasing the logarithmic solution, build the slow one. It fixes what
// "median" actually means, and it is the thing you will compare against when the
// fast version disagrees with you.
//
// TIPS
//   Merging two sorted vectors is the merge step of merge sort:
//       size_t i = 0, j = 0;
//       while (i < a.size() && j < b.size()) {
//           if (a[i] <= b[j]) { out.push_back(a[i]); ++i; }
//           else              { out.push_back(b[j]); ++j; }
//       }
//       while (i < a.size()) { out.push_back(a[i]); ++i; }
//       while (j < b.size()) { out.push_back(b[j]); ++j; }
//   Using size_t for i and j keeps them the same type as size(), so no warning.
//
//   The median of a sorted vector of length n:
//       n odd  -> v[n / 2]
//       n even -> the average of v[n / 2 - 1] and v[n / 2]
//   In C++ `/` on two ints throws the fraction away: (3 + 4) / 2 is 3, not 3.5.
//   Divide by the double literal 2.0 to get a real average:
//       return (v[n / 2 - 1] + v[n / 2]) / 2.0;
//   `n % 2 == 1` tests oddness.

#include "check.h"

// Task 1: merge two ascending vectors into one ascending vector.
//   mergeSorted({1, 3}, {2}) -> [1, 2, 3]
vector<int> mergeSorted(const vector<int>& a, const vector<int>& b) {
    // TODO: the merge step of merge sort
    // >>>
    vector<int> out;
    size_t i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        if (a[i] <= b[j]) { out.push_back(a[i]); ++i; }
        else { out.push_back(b[j]); ++j; }
    }
    while (i < a.size()) { out.push_back(a[i]); ++i; }
    while (j < b.size()) { out.push_back(b[j]); ++j; }
    return out;
    // <<<
    // STUB: return {};
}

// Task 2: median of one ascending, non-empty vector.
//   medianOfSorted({1, 2, 3})    -> 2.0
//   medianOfSorted({1, 2, 3, 4}) -> 2.5
double medianOfSorted(const vector<int>& v) {
    // TODO: split on the parity of the length
    // >>>
    size_t n = v.size();
    if (n % 2 == 1) return v[n / 2];
    return (v[n / 2 - 1] + v[n / 2]) / 2.0;
    // <<<
    // STUB: return 0.0;
}

int main() {
    EXPECT_EQ(mergeSorted(vector<int>({1, 3}), vector<int>({2})),
              vector<int>({1, 2, 3}));
    EXPECT_EQ(mergeSorted(vector<int>({1, 2}), vector<int>({3, 4})),
              vector<int>({1, 2, 3, 4}));
    EXPECT_EQ(mergeSorted(vector<int>({}), vector<int>({3, 4})),
              vector<int>({3, 4}));
    EXPECT_EQ(mergeSorted(vector<int>({5}), vector<int>({})), vector<int>({5}));
    EXPECT_EQ(mergeSorted(vector<int>({1, 4, 9}), vector<int>({2, 3, 10})),
              vector<int>({1, 2, 3, 4, 9, 10}));
    EXPECT_EQ(medianOfSorted(vector<int>({2})), 2.0);
    EXPECT_EQ(medianOfSorted(vector<int>({1, 2, 3})), 2.0);
    EXPECT_EQ(medianOfSorted(vector<int>({1, 2, 3, 4})), 2.5);
    EXPECT_EQ(medianOfSorted(vector<int>({1, 2})), 1.5);
    EXPECT_EQ(medianOfSorted(vector<int>({-3, 1, 1, 5})), 1.0);
    CHECK_REPORT();
}
