// Exercise 131-3  --  every way to chop a string into consecutive pieces
//
// This is the real problem with the palindrome test removed, so the walk is all
// that is left. The state carried by the recursion is a single index: where the
// next piece must start.
//
//   dfs(start):
//       if start == n:                   nothing left to cut
//           record a copy of cur
//           return
//       for end = start .. n-1:          the piece is s[start..end]
//           cur.push_back(s.substr(start, end - start + 1))    // choose
//           dfs(end + 1)                                       // explore
//           cur.pop_back()                                     // un-choose
//
// Same three-line choose / explore / un-choose as day 1, only the choice is
// "how long is the next piece" instead of "which letter comes next". A string
// of length n has 2^(n-1) partitions: between every pair of neighbouring
// characters you either cut or you do not.
//
// TIPS
//   vector<vector<string>> res;      the answers
//   vector<string> cur;              the pieces chosen so far
//   res.push_back(cur);              stores a COPY, so the later pop_back on
//                                    cur cannot damage an answer already stored
//   cur.pop_back();                  removes the last piece
//   int n = (int)s.size();
//   function<void(int)> dfs = [&](int start) {
//       ...
//   };
//   dfs(0);
//   The recursion goes to `end + 1`, not `end`: end is the LAST index of the
//   piece just taken, so the next piece starts one past it. Passing end makes
//   the recursion never shrink the problem and the program hangs.

#include "check.h"

// Task: every partition of s into consecutive non-empty pieces, in the order
// the walk above produces them.
//   allPartitions("abc") -> [["a","b","c"], ["a","bc"], ["ab","c"], ["abc"]]
//   allPartitions("a")   -> [["a"]]
vector<vector<string>> allPartitions(const string& s) {
    // TODO: run the walk
    // >>>
    vector<vector<string>> res;
    vector<string> cur;
    int n = (int)s.size();
    function<void(int)> dfs = [&](int start) {
        if (start == n) {
            res.push_back(cur);
            return;
        }
        for (int end = start; end < n; ++end) {
            cur.push_back(s.substr(start, end - start + 1));
            dfs(end + 1);
            cur.pop_back();
        }
    };
    dfs(0);
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(allPartitions("a"), vector<vector<string>>({{"a"}}));
    EXPECT_EQ(allPartitions("ab"),
              vector<vector<string>>({{"a", "b"}, {"ab"}}));
    EXPECT_EQ(allPartitions("abc"),
              vector<vector<string>>({{"a", "b", "c"},
                                      {"a", "bc"},
                                      {"ab", "c"},
                                      {"abc"}}));
    EXPECT_EQ(allPartitions("abcd").size(), size_t(8));
    EXPECT_EQ(allPartitions("abcde").size(), size_t(16));
    CHECK_REPORT();
}
