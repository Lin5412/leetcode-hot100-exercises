// Exercise 17-3  --  the backtracking skeleton itself
//
// The recursion carries exactly one number: how many positions are already
// filled. Call it depth.
//
//   dfs(depth):
//       if depth == groups.size():        every position is filled
//           record a copy of cur
//           return
//       for each char c in groups[depth]:
//           cur.push_back(c)     // choose
//           dfs(depth + 1)       // explore everything that starts with this choice
//           cur.pop_back()       // un-choose   <-- THIS line is "backtracking"
//
// TIPS -- how to write a recursive helper in C++ that shares state.
//
// (a) recursive lambda (compact, the usual competitive style):
//       function<void(int)> dfs = [&](int depth) {
//           ...
//           dfs(depth + 1);
//       };
//       dfs(0);
//     `function<void(int)>` lives in <functional>. You need the named variable
//     because a bare lambda has no name to call itself with. `[&]` captures every
//     outer variable BY REFERENCE, so res / cur / groups are the same objects.
//
// (b) free helper function (closer to what you already write):
//       void dfs(const vector<string>& groups, size_t depth,
//                string& cur, vector<string>& res) { ... }
//     Pass cur and res by reference so all recursion levels share one copy.
//
// size() returns size_t (unsigned). Comparing it against an int is legal but
// warns; either use size_t for depth or cast with (int)groups.size().

#include "check.h"

// Task: pick one char from groups[0], one from groups[1], ... in that order,
// and return every string you can build. Order of the output does not matter
// here, but building them left to right gives the order below.
//   combine({"ab", "cd"}) -> ["ac", "ad", "bc", "bd"]
//   combine({"a"})        -> ["a"]
//   combine({})           -> []      <-- careful: NOT [""]
vector<string> combine(const vector<string>& groups) {
    // TODO: run the skeleton above
    // >>>
    if (groups.empty()) return {};
    vector<string> res;
    string cur;
    function<void(size_t)> dfs = [&](size_t depth) {
        if (depth == groups.size()) {
            res.push_back(cur);
            return;
        }
        for (char c : groups[depth]) {
            cur.push_back(c);
            dfs(depth + 1);
            cur.pop_back();
        }
    };
    dfs(0);
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(combine(vector<string>({"ab", "cd"})),
              vector<string>({"ac", "ad", "bc", "bd"}));
    EXPECT_EQ(combine(vector<string>({"a"})), vector<string>({"a"}));
    EXPECT_EQ(combine(vector<string>({"ab", "c", "de"})),
              vector<string>({"acd", "ace", "bcd", "bce"}));
    EXPECT_EQ(combine(vector<string>({})), vector<string>({}));
    CHECK_REPORT();
}
