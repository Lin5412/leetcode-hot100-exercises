# 23 参考解讲解

做完题再看。

## 整体思路

`mergeTwo` 已经会了，问题只剩「按什么顺序两两合并」。答案是像淘汰赛一样分轮：一轮之内把第 0 条和第 1 条、第 2 条和第 3 条……分别合并，条数减半；重复到只剩一条为止。

一轮的代价是 O(N)（所有结点各被扫一次），轮数是 log₂k，所以总代价 O(N·log k)。

## 逐段说明

```cpp
if (lists.empty()) return nullptr;
```
唯一的特判。没有它，最后的 `cur[0]` 会在空 vector 上越界——那是未定义行为，不是异常。

```cpp
vector<ListNode*> cur = lists;
```
拷一份再改。`lists` 是调用方传进来的引用，直接在它身上折腾也能 AC，但留着不动更安全，代价只是一个 O(k) 的指针数组。

```cpp
while (cur.size() > 1) {
    vector<ListNode*> nextRound;
    for (size_t i = 0; i < cur.size(); i += 2) {
        if (i + 1 < cur.size()) {
            nextRound.push_back(mergeTwo(cur[i], cur[i + 1]));
        } else {
            nextRound.push_back(cur[i]);
        }
    }
    cur = nextRound;
}
return cur[0];
```
`i += 2` 是两两配对的全部机关。`i + 1 < cur.size()` 判断这一对是否凑得齐；凑不齐说明 `cur[i]` 是落单的最后一条，原样进位，下一轮再给它找对手。

`cur = nextRound;` 是整个 vector 的赋值（拷贝一份指针数组），循环条件随之更新。条数从 k 变成 ⌈k/2⌉，所以循环最多跑 ⌈log₂k⌉ 次。

空链表不需要任何特殊处理：`mergeTwo(A, nullptr)` 的循环一次都不进，直接 `tail->next = A`，返回 A。

## 为什么不能逐条累加

```cpp
ListNode* res = nullptr;
for (ListNode* h : lists) res = mergeTwo(res, h);   // O(k * N)
```
这个写法是对的，但慢。第 i 次调用要重新走一遍已经合好的那 i·(N/k) 个结点，累加起来是 O(k·N)。本题 k 可以到 10⁴、N 可以到 10⁴，10⁸ 次指针操作会 TLE。两两合并把「重复扫描的次数」从 k 降到 log k，这是本题唯一的考点。

## 另一条路：优先队列

```cpp
ListNode* mergeKLists(vector<ListNode*>& lists) {
    auto cmp = [](ListNode* a, ListNode* b) { return a->val > b->val; };
    priority_queue<ListNode*, vector<ListNode*>, decltype(cmp)> pq(cmp);
    for (ListNode* h : lists) {
        if (h != nullptr) pq.push(h);
    }
    ListNode dummy;
    ListNode* tail = &dummy;
    while (!pq.empty()) {
        ListNode* node = pq.top();
        pq.pop();
        tail->next = node;
        tail = node;
        if (node->next != nullptr) pq.push(node->next);
    }
    tail->next = nullptr;
    return dummy.next;
}
```

三个细节：

1. `priority_queue` 默认是**大顶堆**，比较器返回 `a > b` 才得到小顶堆。这个反过来的写法是标准坑。
2. 模板参数要写全三个：元素类型、底层容器、比较器类型。用 lambda 当比较器时类型没有名字，只能 `decltype(cmp)`，并且要把 `cmp` 传进构造函数。
3. 入堆前必须过滤 `nullptr`，否则比较器里 `a->val` 会解引用空指针。

堆里最多 k 个元素，每个结点进出堆各一次，所以是 O(N·log k)，和两两合并同阶。两种都是标准答案，写哪个都行。

## 复杂度

时间 O(N·log k)，N 是总结点数。额外空间 O(k)：两两合并是每轮的新 vector，优先队列是堆本身。返回的链表用的全是原有结点，没有新建。

## exercise 答案要点

- ex1：`int best = -1;` 起手，循环里 `if (lists[i] == nullptr) continue;`，再 `if (best == -1 || lists[i]->val < lists[best]->val) best = i;`。`||` 的短路是这行成立的前提：`best` 还是 -1 时不会去碰 `lists[-1]`。
- ex2：`for (size_t i = 0; i < lists.size(); i += 2)`，配得上对就 `mergeTwo`，配不上就原样 `push_back`。本题的 while 循环里放的就是这一段。
