# 146. LRU Cache

- 难度 Medium | 分组 Linked Lists | 第 14 天第 3 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/lru-cache/

> Linked Lists 组最难的一题，放最后做。它是 Medium，但工作量和思考量都在其他链表题之上。

## 题意

实现一个固定容量的 LRU（最近最少使用）缓存：

- `LRUCache(int capacity)` —— 建一个容量为 capacity 的缓存；
- `int get(int key)` —— 有就返回值，没有返回 `-1`；
- `void put(int key, int value)` —— 有就更新，没有就插入；插入后如果条数超过容量，淘汰**最久没被用过**的那个 key。

`get` 和 `put` 都必须是 O(1) 平均时间。**`get` 和 `put` 都算「用过一次」**，都要把这个 key 刷新成最新。

## 这是一道设计题

前面所有题交的都是一个 `class Solution` 里的一个函数。这题不一样：LeetCode 会真的 `new` 一个你的 `LRUCache` 对象，然后按一串调用序列去调它的方法。所以你提交的是**整个类**，`private:` 部分一起带上。

`solution.cpp` 里有**五个** TODO：构造函数、`get`、`put`，以及两个私有辅助函数 `detach` / `pushFront`。成员变量已经给你写好了——那部分是「设计」，理由见下一节。

## 为什么是哈希表 + 双向链表

两个需求互相打架：

- 「按 key 找到值」要 O(1) → 哈希表；
- 「知道谁最久没用过，并且每次访问都要把某个元素挪到最前面」要 O(1) → 哈希表办不到，它没有顺序。

于是用两个结构，指向同一批结点：

```
head <-> 最近用过 <-> ... <-> 最久没用 <-> tail        （双向链表，只管顺序）
table: key -> 上面那条链里对应结点的地址              （哈希表，只管查找）
```

- `get(key)`：`table` 里一查拿到结点 → 从链表里摘下来 → 插到 `head` 后面 → 返回值。全是 O(1)。
- `put` 淘汰时：`tail->prev` 就是最久没用的那个结点，它自带 `key`，所以能反过来把 `table` 里的那条记录也删掉。**结点里存 key 而不只是 value，就是为了这一步。**

为什么必须是**双向**链表：摘除一个结点要改它前驱的 `next`。单链表拿到结点也找不到前驱，只能 O(n) 从头扫。

为什么两端各放一个**哨兵**结点：有了哨兵，每个真实结点的 `prev` 和 `next` 都保证非空，摘除和插入各自只有一种写法，不用讨论「它是不是第一个/最后一个」。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_dll_sentinels` | 双向链表的两个原子动作：摘除（2 行赋值）与插到哨兵头后面（4 行赋值，顺序不能乱） |
| `ex2_map_of_node_pointers` | `unordered_map<int, Node*>` 的用法：`find` / `end` / `it->second` / `erase` / `count`，以及 const map 上只能用 `at` |
| `ex3_lru_policy` | 淘汰策略本身，用一个 `vector<int>` 模拟，不碰指针。专门用来把「`put` 一个已存在的 key 也要刷新」这条规则钉死 |

本题 = ex1 的链表 + ex2 的哈希表 + ex3 的策略。三个 exercise 各自都不难，难的是把它们接在一起后每条路径都别漏。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 146 ex1`（ex2、ex3 同理）。
2. 全绿后写 `solution.cpp` 里的五个 TODO，跑 `.\tools\run.ps1 146 solution`。
3. 通过后把 `class LRUCache { ... };` 整块（`private:` 一起）粘到 LeetCode 提交。

## 复杂度目标

`get` 和 `put` 都是 O(1) 平均时间（哈希表的平均复杂度）。空间 O(capacity)。

## 易错点

- `put` 一个**已存在**的 key：既要更新 value，也要把它挪到最前面，并且**不能**触发淘汰（条数没变）。这是这题最常见的漏写。
- 淘汰的顺序：先 `detach(lru)`，再 `table.erase(lru->key)`，最后 `delete lru`。`delete` 之后再读 `lru->key` 是读已释放的内存，本地大概率还能跑出对的结果，提交上去就随机出错。
- 判断是否超容量用 `(int)table.size() > cap`。不加 `(int)` 会触发 `-Wall` 的有符号/无符号比较告警。
- 插入的四行赋值有顺序要求：`head->next` 会被最后一行覆盖，所有读旧 `head->next` 的语句都必须排在它前面。
- 容量为 1 也要正确：插入新的之后立刻淘汰刚被挤掉的那个。
- 不要用 `table[key]` 去判断存在性。`operator[]` 在 key 不存在时会**插入**一个默认值（`Node*` 的默认值是空指针），下一步解引用就是空指针崩溃。查存在性用 `find` 或 `count`。

## 卡住了

这题卡住很正常，别硬耗超过半小时。别直接翻 `_reference/`。

