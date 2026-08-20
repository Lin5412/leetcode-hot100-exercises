# 25. Reverse Nodes in k-Group

- 难度 **Hard** | 分组 Linked Lists | 第 13 天第 4 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/reverse-nodes-in-k-group/

## 题意

每 k 个结点一组，把每组内部翻转，返回新链表。结点数不是 k 的整数倍时，**末尾不足 k 个的那一段保持原样**。同样不许改 `val`，只能动指针。

`[1,2,3,4,5]`，k=2 → `[2,1,4,3,5]`；k=3 → `[3,2,1,4,5]`。

## 这是 Linked Lists 组最难的一题

它是 #24 的推广（k=2 时就是 #24），难点有三层：翻转本身、只翻 k 个、把翻完的一段接回原链。所以切成了三个 exercise，每个只管一层。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_reverse_list` | 三指针翻转 `prev / cur / nxt`，链表题第一号肌肉记忆 |
| `ex2_has_k_nodes` | 「先数够不够再动手」：走最多 k 步判断剩余长度，不改动原链 |
| `ex3_reverse_first_k` | 只翻前 k 个，并把翻完的段重新接上后面的部分。返回新头；**新尾就是传进来的那个 head** |

本题 = 用 ex2 判断、用 ex3 翻转，外面套一个逐段前进的循环。`solution.cpp` 里 ex2 和 ex3 已经作为 `private` 成员给你填好了，你写的是拼接的那个循环。

## 唯一需要想明白的事

翻转会让**原来的头变成尾**。这一条把整道题串了起来：

- ex3 里，翻完 k 个之后 `head` 就是这一段的最后一个结点，所以 `head->next = cur;`（cur 停在第 k+1 个）把这一段接回了剩下的链。
- 主循环里，翻完一段之后这段的尾巴同样是「翻转前的段首」，所以下一段的前驱就是它。记住这个指针，下一轮直接用。

主循环需要的状态只有一个：`prevTail`，指向当前这一段的前一个结点。它从 dummy 出发，每翻完一段就变成那一段翻转前的段首。

## 操作步骤

1. 依次填 `exercises/` 里的 TODO，跑 `.\tools\run.ps1 25 ex1`（ex2、ex3 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 25 solution`。
3. 通过后把 `class Solution { ... };` 整块粘到 LeetCode（`private:` 里两个辅助函数一起带上）。

## 复杂度目标

时间 O(n)：`hasAtLeast` 和翻转对同一段各扫一遍，所以每个结点最多被访问两次，仍是线性。额外空间 O(1)——题目的 Follow up 要的就是这个，迭代版天然满足。

## 易错点

- 不足 k 个的尾段**不能翻**。所以每一段动手之前必须先用 `hasAtLeast` 问一句，问的对象是 `prevTail->next`。
- `hasAtLeast` 里走的是形参 `head` 的副本，不会影响调用者的链——但也正因为如此，它只能回答「够不够」，不能顺便把位置带回来。
- ex3 的循环用 `for (int i = 0; i < k; ++i)` 而不是 `while (cur != nullptr)`。写成后者就变成翻整条链了。
- 翻完一段后忘了 `head->next = cur;`，链表会在段尾断掉，返回的结果只有第一段。
- 返回 `dummy.next`，不是 `head`。
- k = 1 时相当于什么都不做，你的代码要能安全地跑完（不能死循环）。

## 卡住了

这题卡住很正常，别硬耗超过二十分钟。

调试建议：先在纸上把 `[1,2,3,4,5]`、k=2 的第一轮画完整——dummy、prevTail、blockTail、翻转后的新头，四个指针各指向谁。第一轮画对了，后面就是重复。

