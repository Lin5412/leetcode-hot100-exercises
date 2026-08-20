# 295. Find Median from Data Stream

- 难度 **Hard** | 分组 Heap | 第 12 天第 2 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/find-median-from-data-stream/

## 题意

设计一个类 `MedianFinder`：

- `addNum(int num)` 往数据流里加一个数；
- `findMedian()` 返回**当前所有数**的中位数（个数为偶数时取中间两个的平均，返回 `double`）。

两个方法各自最多被调用 5×10⁴ 次，所以每次 `findMedian` 都重新排一遍（O(n log n)）会 TLE。

## 这是 Heap 组唯一的 Hard，也是你的第一道设计题

和前面所有题不同的是：**你要交的是一整个类，状态存在成员变量里**，`solution.cpp` 因此有三个空要填 —— `addNum` 的方法体、`findMedian` 的方法体、以及底部的成员声明。三段各有自己的 `// TODO`。

难点不在类怎么写（那是 CS225 的内容），而在选对状态。

## 关键简化：对顶堆

用两个堆把有序序列从中间劈开：

```
   1  2  3  |  4  5  6
   \______/    \______/
   lo：大顶堆   hi：小顶堆
   lo.top()=3   hi.top()=4
```

- `lo` 是**大顶堆**，装较小的那一半，堆顶是这半边最大的；
- `hi` 是**小顶堆**，装较大的那一半，堆顶是这半边最小的；
- 不变量：`lo` 里每个元素 ≤ `hi` 里每个元素，且 `lo.size()` 等于 `hi.size()` 或比它多 1。

两个堆顶正好是切口两侧的元素，中位数只可能是它们之中的一个或它们的平均值 —— 而堆顶是 O(1) 就能拿到的。这就是「用两个堆」的全部动机：**把最需要频繁访问的那一个元素永远顶在能一步够到的位置**。

| exercise | 练的关键点 |
|---|---|
| `ex1_median_by_sorting` | 中位数的定义：奇偶分支，以及 `(a + b) / 2.0` —— 写 `/ 2` 是整数除法，返回类型是 `double` 也救不回来 |
| `ex2_two_heap_tops` | 两个堆的分工：谁装小半边、谁是大顶堆、两个 `top()` 各自是什么含义（这个 exercise 允许先排序，只练分工） |
| `ex3_streaming_balance` | 流式插入后如何恢复不变量：三步无条件转移 + 一次条件回拨，全程不需要拿新元素和任何东西比大小 |

做完 ex3，本题 = 把 ex3 的循环体搬进 `addNum`，把 ex1 的奇偶分支用在两个堆顶上。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 295 ex1`（ex2、ex3 同理）。
2. 全绿后填 `solution.cpp` 的三个 TODO，跑 `.\tools\run.ps1 295 solution`。
3. 通过后把整个 `class MedianFinder { ... };`（含 `private:` 段）粘到 LeetCode 提交，不要带 `main`。

## 复杂度目标

`addNum` O(log n)，`findMedian` O(1)，空间 O(n)。

## 易错点

- **`/ 2.0` 不是 `/ 2`**。`(1 + 2) / 2` 先做整数除法得 1，再转成 1.0 赋给 `double`，错得悄无声息。
- 奇数个元素时 `hi` 可能是空的，这时**不能碰 `hi.top()`**。所以 `findMedian` 必须先判 `lo.size() > hi.size()`。
- 两个堆的大小比较可以直接写 `hi.size() > lo.size()`：两边都是 `size_t`，同类型比较不会告警；和 `int` 比才需要强转。
- 别用 `vector` 存全部数字然后每次排序，也别每次插入时二分找位置再 `insert` —— 后者的插入本身是 O(n) 的搬移，5×10⁴ 次调用会很慢。

## 卡住了

这题卡住很正常，不要硬耗超过二十分钟。

