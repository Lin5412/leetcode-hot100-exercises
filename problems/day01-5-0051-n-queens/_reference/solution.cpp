// 51. N-Queens
// https://leetcode.com/problems/n-queens/
//
// Fill in the method body, run `.\tools\run.ps1 51 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// You may keep isAttacked and buildBoard as private members of the class, or
// inline them. Both are accepted by LeetCode.

#include "check.h"

class Solution {
public:
    vector<vector<string>> solveNQueens(int n) {
        // TODO: exercise 3's walk, storing exercise 1's board instead of counting
        // >>>
        vector<vector<string>> res;
        vector<int> queenCol;
        function<void(int)> dfs = [&](int row) {
            if (row == n) {
                vector<string> board(n, string(n, '.'));
                for (int r = 0; r < n; ++r) board[r][queenCol[r]] = 'Q';
                res.push_back(board);
                return;
            }
            for (int col = 0; col < n; ++col) {
                if (isAttacked(queenCol, col)) continue;
                queenCol.push_back(col);
                dfs(row + 1);
                queenCol.pop_back();
            }
        };
        dfs(0);
        return res;
        // <<<
        // STUB: return {};
    }

private:
    bool isAttacked(const vector<int>& queenCol, int col) {
        int row = (int)queenCol.size();
        for (int r = 0; r < row; ++r) {
            if (queenCol[r] == col) return true;
            if (abs(row - r) == abs(col - queenCol[r])) return true;
        }
        return false;
    }
};

int main() {
    Solution s;
    EXPECT_SET_EQ(s.solveNQueens(1), vector<vector<string>>({{"Q"}}));
    EXPECT_SET_EQ(s.solveNQueens(2), vector<vector<string>>({}));
    EXPECT_SET_EQ(s.solveNQueens(4),
                  vector<vector<string>>({{".Q..", "...Q", "Q...", "..Q."},
                                          {"..Q.", "Q...", "...Q", ".Q.."}}));
    EXPECT_EQ(s.solveNQueens(8).size(), size_t(92));
    CHECK_REPORT();
}
