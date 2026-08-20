# 215. Kth Largest Element in an Array

- 难度 Medium | 分组 Heap | 第 12 天第 1 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/kth-largest-element-in-an-array/

## 题意

返回数组里**第 k 大**的元素。是排序后的第 k 大，不是第 k 大的**不同**值：`[3,2,3,1,2,4,5,5,6]` 的第 4 大是 4（排序后 `6,5,5,4,...`，两个 5 各占一个名次）。题目还问了一句「能不能不排序做」。

## 这是你的第一道 `priority_queue`

堆本身你在 CS225 学过（siftUp / siftDown / 建堆 / O(log n) 的插入删除），**这两个 exercise 只是把它的 STL 拼法喂给你**，算法上没有新东西：

| exercise | 练的关键点 |
|---|---|
| `ex1_max_heap_basics` | `priority_queue<int>` 默认是**大顶堆**；`push` / `top` / `pop` / `size` / `empty`；`pop()` 返回 `void`，要取值必须先 `top()` 再 `pop()`；空堆上 `top()` 是未定义行为 |
| `ex2_min_heap_type` | 小顶堆必须把三个模板参数写全：`priority_queue<int, vector<int>, greater<int>>` |

记住 ex2 那一行，#295、#347 都要用。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 215 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 215 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

两种堆写法都算达标：

- **大小固定为 k 的小顶堆**：每个元素 push 一次，堆超过 k 就 pop 一次，最后 `top()` 就是答案。时间 O(n log k)，空间 O(k)。
- **全量大顶堆**：全塞进去，pop 掉 k-1 个，再 `top()`。时间 O(n + k log n)，空间 O(n)。

`sort` 后取 `nums[n-k]` 是 O(n log n)，LeetCode 也能过，但那正是题目问你「能不能不排序」的那条路，不算达标。

## 易错点

- **第 k 大对应小顶堆，不是大顶堆**。留在大小为 k 的小顶堆里的是「最大的 k 个」，堆顶是这 k 个里最小的那个，也就是第 k 大。方向想反了会得到第 k 小。
- `pop()` 不返回值。`int x = pq.pop();` 编译不过。
- 判断堆是否超员要写 `(int)pq.size() > k`：`size()` 是无符号的，直接和 `int` 比会触发 `-Wall` 的告警。
- 数组里有重复值和负数，都不需要特殊处理，堆天然管得住。

## 卡住了

别直接翻 `_reference/`。

