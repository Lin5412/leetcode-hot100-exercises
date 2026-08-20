# 207. Course Schedule

- 难度 Medium | 分组 Graph（拓扑排序） | 第 10 天第 1 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/course-schedule/

## 题意

共 `numCourses` 门课，编号 `0 .. numCourses-1`。`prerequisites[i] = [a, b]` 表示「要上 a 必须先上 b」。问能否把所有课都上完。课数 ≤ 2000，先修关系 ≤ 5000 条。

## 题目其实在问一件事：这张有向图有没有环

把每门课当一个点，「先修 b 才能上 a」当一条有向边 `b -> a`。能上完所有课 ⇔ 存在一个满足所有先后约束的排列 ⇔ 图里**没有环**。有环的话，环上的课互相等着对方，谁也开不了头。

判环的标准做法是**拓扑排序**（Kahn 算法，BFS 版）：

1. 统计每个点的**入度** = 它还欠多少门先修课；
2. 把所有入度为 0 的点（现在就能上的课）放进队列；
3. 每弹出一个点，就把它的所有后继的入度减一，减到 0 的推进队列；
4. 最后数一数弹出过多少个点。等于总数就是无环，少了就说明剩下的点卡在环里。

不需要单独写判环逻辑，一个计数就够了。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_build_adjacency` | 建图：边表 → `vector<vector<int>>` 邻接表，以及**箭头方向**（`{a,b}` 记成 `adj[b].push_back(a)`） |
| `ex2_indegree` | 入度统计：`vector<int> indeg(numCourses, 0)`，每条边给 `indeg[a]` 加一 |
| `ex3_kahn_peel` | 剥点主循环：`queue<int>` 从入度 0 出发，减一、归零、入队，返回剥掉的点数 |

本题 = ex1 + ex2 一趟循环建好两个数组 + ex3 的剥点 + `removed == numCourses` 的比较。

## 两个数组，两个不同的下标位置

这是本题最容易出错的地方，写之前先默念一遍：

```
pair {a, b}  含义 b -> a
    adj[p[1]].push_back(p[0]);   // 邻接表用 b 当行号
    ++indeg[p[0]];               // 入度加在 a 头上
```

两行用的下标正好相反。写反了会得到一张反向图；本题恰好「反向图有环 ⇔ 原图有环」所以还能过，但这是运气，不是道理，下一道图论题就不会放过你。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 207 ex1`（ex2、ex3 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 207 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

时间 O(V + E) = O(numCourses + prerequisites.size())，每个点入队恰好一次、每条边被扫描恰好一次。空间 O(V + E)（邻接表本身）。

## 易错点

- `vector<vector<int>> adj(numCourses);` 只写一个参数：numCourses 个**空** `vector<int>`。写成 `adj(numCourses, numCourses)` 就变成每行装了一堆 0。
- 入队条件是「减一之后**恰好**等于 0」。写成 `if (indeg[nxt] <= 0)` 会让同一个点被推进队列多次。
- 没有任何先修关系时（`prerequisites` 为空），所有点入度都是 0，全部一次性入队，答案是 `true`。别忘了这条边界。
- 遍历 `prerequisites` 时用 `const vector<int>& p`，不要按值拷贝。
- 队列里存的是**课号 int**，不是 pair。别把 #200 的 `queue<pair<int,int>>` 惯性带过来。

## 卡住了

返回值恒为 `false` 先检查两件事：入度数组是不是全没归零过（方向写反）；有没有忘了先把入度 0 的点推进队列（队列一开始就是空的，循环一次都不跑）。

