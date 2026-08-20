# 51 参考解讲解

做完题再看。

## 整体思路

关键的观察只有一条：**每行恰好一个皇后**。于是搜索的状态就是「前 row 行的皇后各自放在哪一列」，用 `vector<int> queenCol` 表示，`queenCol[r]` 是第 r 行皇后的列号。搜索深度固定为 n，同行冲突天然不存在，只剩列冲突和对角线冲突要判。

剩下的就是和前四题一模一样的模板：逐行枚举列，能放就放，递归，回溯。

## 逐段说明

```cpp
int row = (int)queenCol.size();
for (int r = 0; r < row; ++r) {
    if (queenCol[r] == col) return true;
    if (abs(row - r) == abs(col - queenCol[r])) return true;
}
```
`queenCol.size()` 就是当前要放的行号，不需要额外传参。两个条件分别是同列、同对角线。对角线条件的含义是「行差等于列差」，即两个格子在同一条 45 度斜线上。

```cpp
if (row == n) {
    vector<string> board(n, string(n, '.'));
    for (int r = 0; r < n; ++r) board[r][queenCol[r]] = 'Q';
    res.push_back(board);
    return;
}
```
棋盘只在找到完整解时才构造一次，搜索过程中始终只维护那个轻量的 `queenCol`。这是本题一个值得记住的习惯：**搜索时用最省的状态表示，只在输出时才还原成题目要求的格式**。

```cpp
for (int col = 0; col < n; ++col) {
    if (isAttacked(queenCol, col)) continue;
    queenCol.push_back(col);
    dfs(row + 1);
    queenCol.pop_back();
}
```
和第 46 题的循环结构完全一样，只是过滤条件从 `used[i]` 换成了 `isAttacked`。

## 复杂度

`isAttacked` 是 O(row) 的，搜索树节点数远小于 n^n（剪枝极强），通常记作 O(n! · n)。n ≤ 9 时毫秒级。

## 进阶：O(1) 冲突判定

同一条「左上到右下」的对角线上，`r - c` 是常数；同一条「右上到左下」的对角线上，`r + c` 是常数。所以可以开三个布尔数组：

```cpp
vector<bool> usedCol(n), usedDiag1(2 * n - 1), usedDiag2(2 * n - 1);
// 判定：usedCol[c] || usedDiag1[r - c + n - 1] || usedDiag2[r + c]
```

`r - c` 的范围是 `-(n-1) .. n-1`，所以要加 `n - 1` 的偏移才能当下标。这样判定降到 O(1)，但要维护三组标记的置位与复位。本题不需要，但这个 `r - c` / `r + c` 的技巧在别的棋盘题里会反复出现。

## exercise 答案要点

- ex1：`vector<string> board(n, string(n, '.'));` 然后 `board[r][queenCol[r]] = 'Q';`
- ex2：见上面的 `isAttacked`，注意空棋盘要返回 `false`。
- ex3：走法同上，`row == n` 时 `++total`。自查：n=4 是 2，n=8 是 92。
