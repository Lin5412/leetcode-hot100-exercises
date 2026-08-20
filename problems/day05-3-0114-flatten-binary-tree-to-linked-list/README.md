# 114. Flatten Binary Tree to Linked List

- 难度 Medium | 分组 Binary Tree | 第 5 天第 3 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/flatten-binary-tree-to-linked-list/

## 题意

把二叉树原地摊平成一条「链表」：仍然用 `TreeNode`，每个节点的 `right` 指向前序遍历里的下一个节点，`left` 全部置空。函数返回 `void`，改的是调用者手里那棵树。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_collect_preorder` | 前序遍历收集的是 `vector<TreeNode*>`（节点指针）而不是值。之后写 `res[i]->left` 改的就是树本身 |
| `ex2_chain_up` | 拿到一串顺序正确的节点后，怎么把它们串成一条向右的链：清 `left`、`right` 指下一个、最后一个指空 |

本题 = ex1 收集顺序 + ex2 重新接线。两步分开做，就绕开了这题最大的坑。

## 那个坑

如果你想「一边遍历一边改指针」，很容易写出这样的东西：

```cpp
root->right = root->left;   // 把左子树挪到右边
```

这一行执行完，原来的右子树就再也找不到了——你把唯一指向它的指针覆盖掉了。**先收集、后接线**之所以简单，正是因为所有指针都已经存在 `vector` 里，覆盖谁都丢不了。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 114 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 114 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

时间 O(n)：一次遍历加一次线性接线。额外空间 O(n)，因为存了所有节点指针。

题目的 Follow up 要求 O(1) 额外空间，做法写在 `_reference/notes.md` 里，做完再看。先把 O(n) 的版本写对，那才是这题该拿到的东西。

## 易错点

- 函数返回 `void`。在函数里写 `root = something;` 毫无意义：`root` 只是一份指针副本，改它调用者看不见。你能做的只有**通过**指针去改它指向的节点内容。
- `left` 必须显式置 `nullptr`。只接 `right` 不清 `left`，判题机会告诉你答案里多出一堆左孩子。
- 最后一个节点的 `right` 也要显式置 `nullptr`，否则它还挂着原来的子树。
- 空树要能安全通过：`flatten(nullptr)` 不能崩。
- `nodes.back()` 在空 vector 上是未定义行为，不是异常。判空要用 `nodes.empty()`。

## 卡住了

别直接翻 `_reference/`。

