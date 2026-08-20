# 79 参考解讲解

做完题再看。

## 整体思路

搜索的状态是三个数：当前站在哪个格子 `(r, c)`，以及已经匹配到单词的第几位 `k`。约定 `dfs(r, c, k)` 的含义是「如果 `board[r][c]` 能当 `word[k]`，从这里继续能不能拼完整个单词」。

于是递归只有四句话：

1. `board[r][c] != word[k]`：这一步就配不上，返回 `false`。
2. `k + 1 == word.size()`：最后一位也配上了，返回 `true`。
3. 标记 `(r, c)` 已占用，向四个方向递归，任一分支成功就成功。
4. 无论成败，退出前把标记清掉。

外层再套一个双重循环，把每个格子都当一次起点。

## 逐段说明

```cpp
static const int dr[4] = {-1, 1, 0, 0};
static const int dc[4] = {0, 0, -1, 1};
```
方向数组。`dr[k]` 和 `dc[k]` 必须按下标一一对应，合起来才是一步。`static` 让这两张表只构造一次。四个方向手写成四段 if 也能跑，但那正是漏掉一个方向或写错符号的经典位置。

```cpp
vector<vector<bool>> seen(rows, vector<bool>(cols, false));
```
`vector<T> v(个数, 值)` 这个两参数构造函数，第二个参数会被拷贝到每一格。嵌套一层就得到二维数组。注意 `vector<bool>` 是 STL 里唯一一个特化过的容器（内部按位压缩存储），当布尔标记数组用没问题，但它的 `operator[]` 返回的不是真正的 `bool&`，不要试图取它的引用或地址。

```cpp
if (board[r][c] != word[k]) return false;
if (k + 1 == word.size()) return true;
```
先判字符再判长度，顺序不能反：只有当前字符确实匹配，「已经拼完」才成立。`k` 声明成 `size_t` 就能直接和 `word.size()` 比，不用强转。

```cpp
seen[r][c] = true;
bool found = false;
for (int d = 0; d < 4 && !found; ++d) { ... }
seen[r][c] = false;
return found;
```
用一个 `found` 变量而不是在循环里直接 `return true`，是为了保证「清除标记」这一句一定会执行。直接 return 也对（整条链都要返回，标记不会再被读到），但留一个不干净的状态在数组里，是很容易在别的题上翻车的习惯。循环条件里的 `&& !found` 就是提前退出。

```cpp
for (int r = 0; r < rows; ++r)
    for (int c = 0; c < cols; ++c)
        if (dfs(r, c, 0)) return true;
```
每个格子都试一次起点。`dfs` 自己会检查首字符对不对，所以外层不用再筛。

## 复杂度

时间 O(m · n · 3^L)：`m·n` 个起点，每层除了来路还有 3 个方向。空间 O(m · n) 的 `seen` 加上 O(L) 的递归栈。

## 另一种标记方式

很多人不开 `seen`，而是直接把走过的格子改成一个不可能出现的字符，回来再改回去：

```cpp
char saved = board[r][c];
board[r][c] = '#';
... 递归 ...
board[r][c] = saved;
```

省掉一个二维数组，代价是临时破坏了入参。因为 LeetCode 给的签名是 `vector<vector<char>>& board`（非常量引用），这样写是合法的。两种都常见，`seen` 那种更容易读。

## 题目里那个 follow up

原题最后问「更大的网格怎么剪枝」。常见做法：先统计 `board` 里每个字母出现的次数，如果 `word` 需要的某个字母数量超过网格里的数量，直接返回 `false`；另外如果 `word` 的最后一个字母比第一个字母稀有，就把 `word` 反过来搜（起点越少，搜索树越小）。本题规模用不上。

## exercise 答案要点

- ex1：方向数组 + `if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;`，四条边界缺一不可。
- ex2：`seen[nr][nc] = true;` / 递归 / `seen[nr][nc] = false;` 三行夹住递归，起点在调用前单独标记，`used` 从 1 开始。
- ex3：`if (dfs(idx + 1, sum + nums[idx])) return true; return dfs(idx + 1, sum);`。这就是「取或不取」的二叉递归，后面的 DP 题会反复见到。
