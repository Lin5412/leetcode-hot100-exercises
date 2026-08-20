# 75. Sort Colors

- 难度 Medium | 分组 Misc | 第 19 天第 5 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/sort-colors/

## 题意

数组里只有 0、1、2 三种值（代表红、白、蓝），**原地**把它排成 0 在前、1 在中、2 在后。不许调用库里的排序函数。函数返回 `void`。

进阶要求：**一趟扫描**、常数额外空间。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_counting` | 计数排序两半：`++t[v[i]]`（值即下标）、`out.insert(out.end(), k, x)` 按计数重建 |
| `ex2_zeros_to_front` | 左边界 `low` + 游标 `i`，遇 0 就 `swap` 并右推边界。顺便讲清楚这里为什么可以安全地 `++i` |
| `ex3_twos_to_back` | 右边界 `high` 从右往左收，遇 2 就 `swap` 并 `--high`，**且不能 `++i`**。循环必须用 `while (i <= high)` |

两条路：ex1 单独就是一个完整的两趟解法（官方 hint 给的就是它）；进阶版 = ex2 的左边界和 ex3 的右边界同时跑，就是**荷兰国旗划分**（Dutch national flag），一趟搞定。参考解写的是后者。建议先用 ex1 拿到绿，再改成一趟版。

## 关键：三指针的含义

三个下标把数组切成四段，全程维持这个不变式：

```
[0, low)      全是 0
[low, i)      全是 1
(high, n)     全是 2
[i, high]     还没看过
```

游标 `i` 每步看 `nums[i]`：是 0 就换到 `low` 并把 `low`、`i` 都右推；是 2 就换到 `high` 并把 `high` 左推；是 1 就 `++i` 放着不动。未知区间每步至少缩短 1，所以是一趟 O(n)。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 75 ex1`（ex2、ex3 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 75 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

时间 O(n)，额外空间 O(1)。两趟计数版也是 O(n)，同样满分，只是没吃到 follow-up。

## 易错点

- **和 2 交换之后千万不要 `++i`**。从右边换过来的那个元素从没被检查过，它自己可能就是个 2；跳过它就会在中间留下一个 2。和 0 交换时则可以 `++i`，因为 `low` 位置上的元素要么就是 `i` 自己，要么是 `i` 已经走过的、确定不是 0 的元素。这一处不对称是本题唯一真正的难点，ex2 和 ex3 就是为了把它对比出来。
- 因此**循环不能用 `for (int i = 0; i < n; ++i)`**，那个头部强制每轮 `++i`。用 `while (i <= high)`。
- **循环条件是 `i <= high` 而不是 `i < n`**。越过 `high` 之后全是已确认的 2，再走就会把它们换回来。
- **返回 `void`，不要 `return nums;`**。`solution.cpp` 里每条断言前都重新构造了一个新 `vector`，因为上一次调用已经把旧的改掉了。你自己加测试时也要这样。
- 计数数组别叫 `count`，那个名字被 `std::count` 占着（`using namespace std;`），报错会完全指不到点子上。

## 卡住了

先自己撑十分钟。别直接翻 `_reference/`。

