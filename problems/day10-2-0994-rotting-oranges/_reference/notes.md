# 994 参考解讲解

做完题再看。

## 整体思路

三段，和三个 exercise 一一对应：

1. 扫一遍网格，把所有烂橘子的 `dist` 设为 0 并全部入队（多源播种）；
2. 标准 BFS，每扩散到一个新鲜橘子就写下 `dist = 上一格 + 1`；
3. 再扫一遍网格，只看新鲜格：有一个 `dist == -1` 就返回 -1，否则返回它们里面最大的 `dist`。

为什么最大值就是答案：整个过程结束的那一刻，等于**最后一个**橘子烂掉的时刻，而每个橘子烂掉的时刻就是它到最近烂源的距离。

## 多源 BFS 为什么是对的

BFS 的正确性只依赖一件事：队列中元素的距离是非递减的，且相差不超过 1。一开始把所有源点以距离 0 压进去，这个性质天然成立；之后每次扩散都只产生「当前距离 + 1」的元素，性质保持。于是每个格子第一次被写入的 `dist` 就是它到**最近**源点的最短距离。

换句话说，多源 BFS 等价于「新建一个虚拟超级源点，向所有真实源点连一条 0 权边」。不需要为每个源点各跑一次 BFS。

## 逐段说明

```cpp
vector<vector<int>> dist(rows, vector<int>(cols, -1));
queue<pair<int, int>> q;
for (...) if (grid[r][c] == 2) { dist[r][c] = 0; q.push(make_pair(r, c)); }
```
`dist` 一身两职：-1 表示没到过（visited 的角色），非负表示第几分钟到的。这样就不用再开一个 `visited` 数组。

```cpp
if (grid[nr][nc] != 1 || dist[nr][nc] != -1) continue;
dist[nr][nc] = dist[cur.first][cur.second] + 1;
q.push(make_pair(nr, nc));
```
只有新鲜橘子会被点燃；已经写过 `dist` 的不再处理，保证每格入队一次。和 #200 一样，标记（这里是写 `dist`）发生在 push 的旁边。

```cpp
int best = 0;
for (...) {
    if (grid[r][c] != 1) continue;
    if (dist[r][c] == -1) return -1;
    best = max(best, dist[r][c]);
}
return best;
```
`best` 初值 0 顺带解决了「网格里根本没有新鲜橘子」的情况：循环一次都不更新，直接返回 0。这是本题最常被漏掉的边界。

注意判定顺序：先跳过非新鲜格，再判 -1，最后取最大。三者顺序换了就会把空格子的 -1 误判成「烂不掉」。

## 复杂度

时间 O(m·n)：播种一遍、BFS 每格进出一次、读答案一遍。空间 O(m·n)。m, n ≤ 10，实际规模只有 100 格。

## 另一种常见写法

用 `grid` 自己当 visited（烂到就改成 2），配一个 `fresh` 计数器，按层推进：

```cpp
while (!q.empty() && fresh > 0) {
    int levelSize = (int)q.size();          // 和 #102 层序遍历同一个技巧
    for (int t = 0; t < levelSize; ++t) { ...扩散一格... }
    ++minutes;
}
return fresh == 0 ? minutes : -1;
```

要点是先取下 `q.size()` 固定本层的元素个数，再在循环里 push 下一层。写对了同样是 O(m·n)，但比 `dist` 版多两个容易写错的地方：`minutes` 什么时候加一，以及 `fresh > 0` 这个提前退出条件不能省（否则最后一层扩散完还会白加一分钟）。参考解选 `dist` 版就是为了绕开这两个坑。

## exercise 答案要点

- ex1：双重循环把每个 `2` 入队，再 `while (!q.empty()) { out.push_back(q.front()); q.pop(); }`。队列先进先出，所以输出就是行优先顺序。
- ex2：`dist` 初值 -1，起点置 0，扩散时 `dist[nr][nc] = dist[cur.first][cur.second] + 1;`。墙和被墙隔断的格子保持 -1。
- ex3：三种情况的顺序是「不是新鲜就跳过 → dist 为 -1 就返回 -1 → 取最大」，`best` 初值 0。
