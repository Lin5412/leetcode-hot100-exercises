# 283. Move Zeroes

- 难度 Easy | 分组 Two Pointers | 第 18 天第 4 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/move-zeroes/

## 题意

把数组里所有的 0 移到末尾，非 0 元素保持原有的相对顺序。**必须原地修改**，不能另开一个数组再拷回来。

例：`[0,1,0,3,12]` → `[1,3,12,0,0]`。

## 和前面几题不一样的地方：返回 void

签名是 `void moveZeroes(vector<int>& nums)`。没有返回值，「答案」就是调用结束后 `nums` 自己的样子。参数上那个 `&` 是整道题的前提：它让形参 `nums` 就是调用方那个数组本身，你写进去的每一格都直接落在对方身上。

所以本地 `solution.cpp` 的断言检查的是数组，而不是返回值，并且每条断言前都重新造一遍输入数组（前一次调用已经把它改掉了）。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_inplace_reference` | `vector<int>&` 形参、void 函数、`swap(v[i], v[j])`；以及非 const 引用只能绑具名变量这件事 |
| `ex2_write_pointer` | 快慢下标：`read` 扫全程，`write` 只在保留元素时前进。这是原地压缩的通用模板 |
| `ex3_fill_tail` | 收尾：把 `write` 之后的格子全部写成 0 |

本题 = ex2 + ex3，两段循环，各三四行。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 283 ex1`（ex2、ex3 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 283 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

时间 O(n)，额外空间 O(1)。

题目 follow-up 问「能不能减少总操作次数」：把两遍循环改成一遍 `swap` 就行（见 notes），但两遍写法更好读，复杂度完全一样。

## 易错点

- **别忘了写变量类型**。`int write = 0;` 里的 `int` 漏掉，编译器会去找别处叫 `write` 的东西，报错信息跟你的本意毫无关系。这是你目前最高频的单一错误。
- ex2 之后数组尾部残留的是旧数据，不是 0。必须有 ex3 那一步把尾巴清掉。
- `write` 只有在真的写了一个非 0 元素时才 `++`。放到 if 外面就退化成 `read`，整个数组原样不动。
- `for (int i = 0; i < (int)nums.size(); ++i)`：`size()` 是无符号的，跟 `int` 直接比会有告警。本项目开了 `-Wall`，告警就是错。
- 别用「找到 0 就 `erase` 再 `push_back(0)`」：`erase` 是 O(n) 的元素搬移，整体退化成 O(n²)。

## 卡住了

别直接翻 `_reference/`。

