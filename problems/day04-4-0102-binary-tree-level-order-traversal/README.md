# 102. Binary Tree Level Order Traversal

- 难度 Medium | 分组 Binary Tree | 第 4 天第 4 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/binary-tree-level-order-traversal/

## 题意

给二叉树的根节点，按层返回所有节点的值：第 0 层一个 `vector<int>`，第 1 层一个，以此类推，每层内部从左到右。空树返回 `[]`。

Binary Tree 组共 14 题。先把 BFS 的工具（`queue`）拿到手，#199 会看到同一件事也能用 DFS 做。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_bfs_queue` | `queue<TreeNode*>` 的全部 API：`push` / `front` / `pop` / `empty`，以及「取出一个」必须是两行 |
| `ex2_level_sizes` | 分层的唯一诀窍：进内层循环前先 `int levelSize = (int)q.size();` 快照 |

本题 = ex1 的队列走法 + ex2 的分层切法 + 每层把值收进一个 `vector<int>` 再 `push_back` 进结果。

## 操作步骤

1. 按顺序打开 `exercises/` 里的文件，只填 `// TODO` 下面那段。文件顶部的 TIPS 就是你需要的全部语法。
2. 每写完一个就跑：`.\tools\run.ps1 102 ex1`（换成 ex2）。绿了再进下一个。
3. 两个 exercise 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 102 solution`。
4. 本地通过后，把 `class Solution { ... };` 整块（不要带下面的 `main`）粘到 LeetCode 提交。

## 复杂度目标

每个节点进队出队各一次，时间 O(n)。队列最大装一整层，最坏是最后一层的 n/2 个节点，额外空间 O(n)。

## 易错点

- **千万别把空孩子压进队列**。压进去之后 `cur->left` 就是对空指针解引用，直接崩。判断写在压入处：`if (cur->left != nullptr) q.push(cur->left);`
- `q.pop()` 不返回任何东西。要拿值必须先 `q.front()` 再 `q.pop()`，两行缺一不可。
- `levelSize` 必须在内层循环开始**之前**取。写成 `for (int i = 0; i < (int)q.size(); ++i)` 会边走边变，一层永远切不干净。
- `q.size()` 是 `size_t`（无符号），和 `int i` 比较会触发 `-Wall` 告警，加 `(int)` 转一下。
- 空树返回 `[]`，不是 `[[]]`。入口先判 `root == nullptr`。

## 卡住了

先自己撑十分钟。别直接翻 `_reference/`。

