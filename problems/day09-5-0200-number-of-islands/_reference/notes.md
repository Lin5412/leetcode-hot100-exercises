# 200 参考解讲解

做完题再看。

## 整体思路

把每个格子看成图的一个点，上下左右相邻且都是陆地的两个格子之间有一条边。于是「岛的个数」= 这张图里陆地点构成的**连通块个数**。

数连通块的模板永远是同一个：外层扫过所有点，遇到没访问过的点就把计数加一，然后用一次 BFS 或 DFS 把它所在的整个连通块标记掉。每个格子最多被搜索访问一次，所以总时间是 O(m·n)，与岛的形状无关。

参考解用 BFS（队列），因为它没有递归深度风险；换成 DFS 结果完全一样。

## 逐段说明

```cpp
int rows = (int)grid.size();
int cols = (int)grid[0].size();
```
题目保证 `m, n >= 1`，所以 `grid[0]` 一定存在，不用判空。

```cpp
static const int dr[4] = {-1, 1, 0, 0};
static const int dc[4] = {0, 0, -1, 1};
```
上、下、左、右。`static const` 让这两张表只构造一次。顺序无所谓，只要两个数组对齐。

```cpp
vector<vector<bool>> visited(rows, vector<bool>(cols, false));
```
和网格同形的标记数组。也可以省掉它、把访问过的陆地改写成 `'0'`（沉岛），代价是破坏调用者的数据 —— README 里讲了为什么参考解不这么做。

```cpp
if (grid[r][c] != '1' || visited[r][c]) continue;
++islands;
```
外层扫描的全部逻辑。注意计数发生在**开始搜索之前**：发现一个新的起点就等于发现一个新岛，搜索只负责把它整块清掉。

```cpp
queue<pair<int, int>> q;
visited[r][c] = true;
q.push(make_pair(r, c));
while (!q.empty()) {
    pair<int, int> cur = q.front();
    q.pop();
    ...
}
```
BFS 的固定开头。`front()` 与 `pop()` 是两个动作，`pop()` 不返回值，所以必须先取后删。

```cpp
if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
if (grid[nr][nc] != '1' || visited[nr][nc]) continue;
visited[nr][nc] = true;
q.push(make_pair(nr, nc));
```
两条守卫的顺序不能换：先确认下标合法，才能去读 `grid[nr][nc]`。

标记写在 `push` 旁边，这是本题唯一真正的性能陷阱。若改成出队时才标记，一个格子会被它的每个已访问邻居各推一次，300×300 的棋盘测试会立刻显形。

## 复杂度

时间 O(m·n)，空间 O(m·n)。最坏情况（整张图全是陆地）队列里最多同时装一层，约 O(min(m,n)) 个元素，但 `visited` 本身就是 O(m·n)，所以总空间还是 O(m·n)。

## 与 DFS 版的差别

递归版把队列换成调用栈，代码更短：

```cpp
function<void(int, int)> dfs = [&](int r, int c) {
    visited[r][c] = true;
    for (int k = 0; k < 4; ++k) { ...; dfs(nr, nc); }
};
```

风险是深度：300×300 全陆地时递归可达 9 万层，本地 `-O2` 编译能过，但在栈更小的环境里可能爆栈。规模再大一档就应该换队列。

## exercise 答案要点

- ex1：四次 `nr = r + dr[k]` / `nc = c + dc[k]`，越界的 `continue`，其余 `out.push_back(make_pair(nr, nc));`。
- ex2：`visited` 与计数都放在进入递归的第一行；起点是水时直接返回 0。
- ex3：与参考解的 BFS 段落逐字相同，只是把 `++islands` 换成 `++total`。
