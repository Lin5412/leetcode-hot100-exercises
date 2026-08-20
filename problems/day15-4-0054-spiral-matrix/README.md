# 54. Spiral Matrix

- 难度 Medium | 分组 Matrix | 第 15 天第 4 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/spiral-matrix/

## 题意

给一个 m × n 的矩阵（不一定是方阵），按顺时针螺旋的顺序返回它的所有元素。

```
1 2 3
4 5 6    --->   [1, 2, 3, 6, 9, 8, 7, 4, 5]
7 8 9
```

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_segment_walk` | 一次直线行走：行走时行号固定、列号动，列走时反过来；`from > to` 时怎么用 `step = (from <= to) ? 1 : -1` 统一正反两个方向 |
| `ex2_one_ring` | 用 `top / bottom / left / right` 四个边界描述一个矩形，按顺时针读出它的**外圈**，以及「只剩单行或单列时后两趟必须跳过」这个唯一的坑 |

本题 = ex2 读一圈 → `++top; --bottom; ++left; --right;` 收缩一格 → 重复，直到 `top > bottom` 或 `left > right`。

## 思路：不要想「转弯」，要想「一圈一圈剥」

想成「走一步、撞墙就右转」会逼你维护方向、维护 visited 标记，代码长且容易死循环。官方 hint 给的才是正路：用四个边界变量圈出当前还没读的那个矩形，一次读掉它一整圈的边框，然后四个边界各往里挪一格，剩下的还是一个矩形，递归地重复。整个过程只有加减 1，没有方向状态。

## 操作步骤

1. 按顺序打开 `exercises/` 里的文件，只填 `// TODO` 下面那段。文件顶部的 TIPS 就是你需要的全部语法。
2. 每写完一个就跑：`.\tools\run.ps1 54 ex1`（换成 ex2）。绿了再进下一个。
3. 两个 exercise 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 54 solution`。
4. 本地通过后，把 `class Solution { ... };` 整块（不要带下面的 `main`）粘到 LeetCode 提交。

## 复杂度目标

时间 O(m·n)，每个格子恰好被读一次。额外空间 O(1)（不算返回的那个 vector）。

## 易错点

- **剩单行或单列时重复读**。当 `top == bottom`，读完上边一行后再去读「下边一行」，就是把同一行倒着又读了一遍；`left == right` 时对左右两列同理。所以第 3、4 趟必须包在 `if (top < bottom && left < right)` 里。这是本题唯一真正的坑，`[[1,2,3,4,5]]` 和 `[[1],[2],[3]]` 两个用例专门查它。
- **四个角被读两次**。第 2 趟从 `top + 1` 开始、第 3 趟从 `right - 1` 开始、第 4 趟到 `top + 1` 为止，这些 ±1 就是为了避开角。
- 行数是 `matrix.size()`，列数是 `matrix[0].size()`（`matrix[0]` 本身是一个 `vector<int>`）。别写成 `matrix.size()` 兼作两者，本题不是方阵。
- `(int)matrix[0].size() - 1`：`size()` 是无符号的，忘了转 `int` 时「0 减 1」不是 -1 而是一个巨大的正数，循环直接失控。
- 结果要 `push_back` 进一个 `vector<int>`，不要试图预先算好长度再按下标写。

## 卡住了

先自己撑十分钟。别直接翻 `_reference/`。

