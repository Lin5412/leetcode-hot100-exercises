// Exercise 139-3  --  building the prefix table yourself: boundary and order
//
// Exercise 2 filled one cell given the earlier ones. This exercise fills all of them,
// which needs the two remaining decisions.
//
// Boundary. ok[0] describes the empty prefix, and the empty prefix always splits
// -- into zero words. Nothing computes that cell; you assign it. Every later cell
// ultimately traces back to it, so if ok[0] is left false the whole table stays
// false and the bug looks like "my transition is broken" when it is not.
//
// Order. Cell i reads cells 0..i-1 only. So i ascending, from 1 to n, is legal,
// and there is nothing subtler to decide here -- unlike problem 5, where the
// two-dimensional table forced a fill by increasing length.
//
// To keep the original problem yours to assemble, the question here is changed
// from "can it be split?" to "in how many ways can it be split?". The table
// becomes int instead of bool and OR becomes +:
//
//     ways[0] = 1                                  the empty prefix: one way
//     ways[i] = sum over j of ways[j] * (s[j..i-1] is a word ? 1 : 0)
//
// Note how the boundary reads in this version: "one way, namely take nothing".
// That is the same statement as ok[0] = true, in counting form.
//
// TIPS
//   int n = (int)s.size();
//   unordered_set<string> dict(words.begin(), words.end());
//   vector<int> ways(n + 1, 0);          n+1 cells: lengths 0..n
//   ways[0] = 1;
//   for (int i = 1; i <= n; ++i)         note <= n, the table has an extra cell
//   for (int j = 0; j < i; ++j)
//   if (dict.count(s.substr(j, i - j)) > 0) ways[i] += ways[j];
//   return ways[n];
//   Do NOT break out of the inner loop here: every split point contributes.

#include "check.h"

// Task: how many different ways can s be cut into dictionary words? Words may be
// reused any number of times.
//   countSegmentations("aaa", {"a", "aa"}) -> 3     a|a|a, a|aa, aa|a
//   countSegmentations("leetcode", {"leet", "code"}) -> 1
int countSegmentations(const string& s, const vector<string>& words) {
    // TODO: build the prefix table, boundary first, i ascending
    // >>>
    int n = (int)s.size();
    unordered_set<string> dict(words.begin(), words.end());
    vector<int> ways(n + 1, 0);
    ways[0] = 1;
    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < i; ++j) {
            if (dict.count(s.substr(j, i - j)) > 0) ways[i] += ways[j];
        }
    }
    return ways[n];
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(countSegmentations("aaa", vector<string>({"a", "aa"})), 3);
    EXPECT_EQ(countSegmentations("aaaa", vector<string>({"a", "aa"})), 5);
    EXPECT_EQ(countSegmentations("leetcode", vector<string>({"leet", "code"})), 1);
    EXPECT_EQ(countSegmentations("applepenapple", vector<string>({"apple", "pen"})), 1);
    EXPECT_EQ(countSegmentations("catsandog",
                                 vector<string>({"cats", "dog", "sand", "and", "cat"})), 0);
    EXPECT_EQ(countSegmentations("abc",
                                 vector<string>({"a", "b", "c", "ab", "bc", "abc"})), 4);
    EXPECT_EQ(countSegmentations("abc", vector<string>({"x"})), 0);

    // The empty string has exactly one segmentation, which is what ways[0] = 1
    // says. Get this cell wrong and every other answer is 0.
    EXPECT_EQ(countSegmentations("", vector<string>({"a"})), 1);
    CHECK_REPORT();
}
