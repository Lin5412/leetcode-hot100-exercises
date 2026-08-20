# 155. Min Stack

- 难度 Medium | 分组 Stack | 第 17 天第 3 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/min-stack/

## 题意

设计一个栈，支持 `push` / `pop` / `top`，并且 `getMin()` 返回栈中最小值——**四个操作都要 O(1)**。

## 这是 Stack 组唯一的设计题，交题方式不同

LeetCode 给的签名不是一个函数，而是**一整个 `MinStack` 类**。所以：

- `solution.cpp` 里要填的是**五个方法体**，每个方法各有自己的 `// TODO`。
- 私有区里已经给了 `stack<int> values;`。你很可能需要**再加一个成员**，自己写上去。
- 提交时把整个 `class MinStack { ... };` 粘过去（含 `private:` 部分），不要带 `main`。

题目保证 `pop` / `top` / `getMin` 只会在非空栈上调用，所以不用写任何空栈保护。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_running_min` | 前缀最小值序列：`min(v[0..i])` 每一项等于「上一项和新值中较小的那个」，一次扫描就能得到，永远不用重算 |
| `ex2_sum_stack` | 类里放一个 `stack<int>` 成员 + 一份派生状态，**每个改动容器的方法都必须同步更新它**。这是设计题最经典的 bug 来源 |

ex2 用的是 sum，一个 int 就够；本题要的是 min，一个 int 不够。想清楚这个差别，题就做完了。

## 关键：为什么一个 `int minValue` 不行

`push` 时更新最小值很容易：`if (value < minValue) minValue = value;`。问题出在 `pop`：把当前最小值弹掉之后，剩下元素的最小值是多少？没有任何算术能从一个 int 里"减回去"——sum 可以（`total -= x`），min 不行，信息已经丢了。

所以最小值必须**按层保存**：栈里每一层都记住"到这一层为止的最小值"。而这个东西的增删节奏和主栈完全同步，于是它就是第二个栈。ex1 算的那串前缀最小值，正是这第二个栈从底到顶的内容。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 155 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`（五个方法体），跑 `.\tools\run.ps1 155 solution`。
3. 通过后把整个 `class MinStack { ... };` 粘到 LeetCode 提交。

## 复杂度目标

四个操作都是 O(1)。空间 O(n)：两个栈，各 n 个元素。

## 易错点

- **相等的最小值也要压进辅助栈**。`push` 的条件写 `value <= mins.top()` 而不是 `<`。反例：push -2、push -2、pop，如果第二个 -2 没进辅助栈，pop 会把唯一那份最小值弹掉，`getMin()` 就错了。
- `pop()` 必须同时弹两个栈。只弹一个，两个栈立刻错位，而且错误要过好几步才暴露出来。
- 第一次 push 时辅助栈是空的，`mins.top()` 会是未定义行为。条件要写成 `if (mins.empty() || value <= mins.top())`，靠 `||` 的短路求值挡住。
- `stack<int> values;` 这种成员不需要在构造函数里初始化，对象一建好它就是空栈。构造函数留空即可。

## 卡住了

这题的难点全在上面那节"为什么一个 int 不行"，想通了代码只有十行。

