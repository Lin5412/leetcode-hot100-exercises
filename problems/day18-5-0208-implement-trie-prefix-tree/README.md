# 208. Implement Trie (Prefix Tree)

- 难度 Medium | 分组 Trie | 第 18 天第 5 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/implement-trie-prefix-tree/

## 题意

实现一个 `Trie`（前缀树）类，支持三个操作：

- `void insert(string word)`：把 `word` 存进去；
- `bool search(string word)`：`word` 是否被存过；
- `bool startsWith(string prefix)`：是否存过某个以 `prefix` 开头的单词。

输入只含小写字母，总调用次数最多 3e4。

## 这是一道设计题

前面所有题都是「填一个函数」，这题是「实现一整个类」——LeetCode 会构造你的对象，然后按某个顺序调用它的方法。所以 `solution.cpp` 里有**四个空**，每个都有自己的 `// TODO`：`insert`、`search`、`startsWith`，以及一个私有辅助函数 `walk`。提交时 `struct TrieNode` 和 `class Trie` 要**一起**粘过去。

## Trie 是什么（CS225 没讲过这个结构，这段要读）

Trie 是一棵树，但它和你熟悉的 BST 有两点不同：

**第一，字母存在边上，不存在结点里。** 一个结点不记录任何字符；你走过哪条边，才决定了拼出的是哪个字母。所以结点只需要装两样东西：

```cpp
struct TrieNode {
    TrieNode* kids[26] = {};   // kids[0] 是走 'a' 的那条边 ... kids[25] 是 'z'
    bool isEnd = false;        // 有没有单词正好在这里结束
};
```

`kids[26]` 就是 26 个孩子指针，全部初始化成 `nullptr`；空指针表示「没有这条边」，同时也就表示叶子——没有单独的叶子类型。`= {}` 是花括号值初始化，帮你把 26 个指针一次性清成 nullptr。

**第二，根结点代表空串，一个结点代表的字符串是「从根走到它」的那条路径。** 所以存 `"cat"` 和 `"car"` 一共只要 4 个结点（`c`、`ca`、`cat`、`car`），公共前缀 `ca` 是共享的。这个共享正是 Trie 存在的理由：查「有没有单词以某个前缀开头」只要顺着这个前缀往下走一趟，代价只跟前缀长度有关，跟你存了多少个单词**完全无关**。

**`isEnd` 是另一半关键。** 插入 `"apple"` 之后，`"app"` 这个结点是存在的（路上必经），但它的 `isEnd` 是 `false`：`"app"` 是某个单词的前缀，但它本身没被存过。`search` 和 `startsWith` 的全部区别就是这一个标记——两者都走同一趟路，走到了就是 `startsWith` 的答案，走到了**且** `isEnd` 为真才是 `search` 的答案。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_node_struct` | 结点的结构本身：26 个孩子指针 + `isEnd`，以及 `c - 'a'` 把字母转成 0..25 的下标 |
| `ex2_walk_down` | 沿着字符往下走：走不通就返回 `nullptr`。exercise 里的样例树是手工一个结点一个结点接出来的，照着看能把结构看明白 |
| `ex3_insert_chain` | 插入 = 同一趟走法，只是遇到空边就 `new` 一个结点接上；走完在最后一个结点上打 `isEnd = true` |

本题 = ex2 变成成员函数 `walk`，ex3 变成 `insert`，`search` / `startsWith` 各是 `walk` 之上的一行。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 208 ex1`（ex2、ex3 同理）。
2. 全绿后写 `solution.cpp`——注意里面有四个空，跑 `.\tools\run.ps1 208 solution`。
3. 通过后把 `struct TrieNode` 和 `class Trie { ... };` 两块（不带 `main`）一起粘到 LeetCode 提交。

## 复杂度目标

三个操作都是 O(L)，L 是传入字符串的长度，与已存单词数量无关。空间 O(所有插入单词的总长度 × 26)。

## 易错点

- **`isEnd = true` 要写在循环外面**，插入走完之后只打一次。写在循环里等于把每个前缀都标成单词，插了 `"apple"` 之后 `search("app")` 就会错误地返回 true。
- 走一步是两句：`if (node->kids[k] == nullptr) node->kids[k] = new TrieNode();` 然后 `node = node->kids[k];`。漏掉第二句就永远停在根上，最后接出来的是一个 26 叉的星形而不是一条链。
- `search` 里 `walk` 可能返回 `nullptr`，必须先判空再取 `isEnd`：`return node != nullptr && node->isEnd;`。顺序反了就是空指针解引用，直接崩。
- `int k = c - 'a';` 得到的是 0..25。题目保证全是小写字母，不用处理其他字符。
- 本题参考解把根结点写成了 `TrieNode root;`（一个值成员，不是指针），构造函数因此什么都不用做，也永远不会有「根是空指针」的问题。孩子结点仍然要 `new`。

## 卡住了

别直接翻 `_reference/`。

