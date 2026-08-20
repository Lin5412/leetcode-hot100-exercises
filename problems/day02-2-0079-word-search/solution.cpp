// 79. Word Search
// https://leetcode.com/problems/word-search/
//
// Fill in the method body, run `.\tools\run.ps1 79 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// The search carries one extra number next to the cell: k, how many characters
// of word are already matched. (r, c) must hold word[k].
//
//   dfs(r, c, k):
//       if board[r][c] != word[k]: return false
//       if k + 1 == word.size(): return true          // the whole word is matched
//       mark (r, c) as seen
//       for each in-bounds, unseen neighbour: if dfs(nr, nc, k + 1) -> found
//       un-mark (r, c)
//       return found
//
// Then try every cell as a starting point.

#include "check.h"

class Solution {
public:
    bool exist(vector<vector<char>>& board, string word) {
        // TODO: exercise 1's steps, exercise 2's marking, exercise 3's early return
        return false;
    }
};

int main() {
    Solution s;
    vector<vector<char>> board = {{'A', 'B', 'C', 'E'},
                                  {'S', 'F', 'C', 'S'},
                                  {'A', 'D', 'E', 'E'}};
    EXPECT_TRUE(s.exist(board, "ABCCED"));
    EXPECT_TRUE(s.exist(board, "SEE"));
    EXPECT_FALSE(s.exist(board, "ABCB"));
    EXPECT_TRUE(s.exist(board, "A"));
    EXPECT_FALSE(s.exist(board, "Z"));
    EXPECT_TRUE(s.exist(board, "ASA"));
    EXPECT_FALSE(s.exist(board, "ABCEEE"));
    vector<vector<char>> single = {{'A'}};
    EXPECT_TRUE(s.exist(single, "A"));
    EXPECT_FALSE(s.exist(single, "AA"));
    vector<vector<char>> line = {{'A', 'B'}};
    EXPECT_TRUE(s.exist(line, "BA"));
    EXPECT_FALSE(s.exist(line, "ABA"));
    CHECK_REPORT();
}
