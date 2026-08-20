// Exercise 15-3  --  skipping a run of equal values in a sorted array
//
// Sorting does one more thing besides making two pointers work: it puts equal
// values next to each other. Once they are neighbours, "have I already used
// this value here?" stops needing a set -- it is just "is it the same as the
// previous one?".
//
// Two spellings of the same idea, and you need both:
//
//   (a) at the START of an iteration, refuse to start a second run of the
//       same value:
//           if (i > 0 && v[i] == v[i - 1]) continue;
//       The `i > 0 &&` guard is not optional: at i == 0 the index i - 1 does
//       not exist. Reading v[-1] does not crash loudly, it silently reads
//       garbage.
//
//   (b) AFTER you consumed a value, walk forward past its copies:
//           while (j + 1 < n && v[j + 1] == v[j]) ++j;
//       Same guard discipline: test the index is in range BEFORE using it.
//
// TIPS
//   continue;                 skip the rest of this iteration of the loop
//   (int)v.size()             cast once into an int variable n and use n
//   res.push_back(v[i]);      as usual

#include "check.h"

// Task 1: the distinct values of a sorted vector, still sorted. Use idiom (a);
// do not use a set and do not use std::unique.
//   distinctValues({1, 1, 2, 2, 2, 3}) -> [1, 2, 3]
//   distinctValues({})                 -> []
vector<int> distinctValues(const vector<int>& v) {
    // TODO: keep v[i] only when it differs from the value before it
    // >>>
    vector<int> res;
    for (int i = 0; i < (int)v.size(); ++i) {
        if (i > 0 && v[i] == v[i - 1]) continue;
        res.push_back(v[i]);
    }
    return res;
    // <<<
    // STUB: return {};
}

// Task 2: given a position i, return the first index AFTER i that holds a
// different value; return v.size() when there is none. Use idiom (b).
//   firstDifferentAfter({1, 1, 2, 2, 2, 3}, 0) -> 2
//   firstDifferentAfter({1, 1, 2, 2, 2, 3}, 2) -> 5
//   firstDifferentAfter({1, 1, 2, 2, 2, 3}, 5) -> 6
int firstDifferentAfter(const vector<int>& v, int i) {
    // TODO: advance while the NEXT element still equals v[i]
    // >>>
    int j = i;
    while (j + 1 < (int)v.size() && v[j + 1] == v[i]) ++j;
    return j + 1;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(distinctValues(vector<int>({1, 1, 2, 2, 2, 3})),
              vector<int>({1, 2, 3}));
    EXPECT_EQ(distinctValues(vector<int>({-1, -1, -1})), vector<int>({-1}));
    EXPECT_EQ(distinctValues(vector<int>({1, 2, 3})), vector<int>({1, 2, 3}));
    EXPECT_EQ(distinctValues(vector<int>({})), vector<int>({}));
    vector<int> v = {1, 1, 2, 2, 2, 3};
    EXPECT_EQ(firstDifferentAfter(v, 0), 2);
    EXPECT_EQ(firstDifferentAfter(v, 1), 2);
    EXPECT_EQ(firstDifferentAfter(v, 2), 5);
    EXPECT_EQ(firstDifferentAfter(v, 5), 6);
    CHECK_REPORT();
}
