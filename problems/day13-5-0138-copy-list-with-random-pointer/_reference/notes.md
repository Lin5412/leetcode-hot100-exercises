# 138 参考解讲解

做完题再看。

## 整体思路

两趟。第一趟按 `next` 顺序给每个原结点造一个副本，并把「原结点 → 副本」记进 `unordered_map<Node*, Node*>`；第二趟再走一遍原链，把每个副本的 `random` 指向「原结点的 random 目标」所对应的副本。

指针本身就是完美的哈希键：它是一个地址，唯一且可比较，`unordered_map` 默认就能哈希它，不需要写任何比较器或哈希函数。

## 逐段说明

```cpp
unordered_map<Node*, Node*> mapping;
Node dummy(0);
Node* tail = &dummy;
for (Node* cur = head; cur != nullptr; cur = cur->next) {
    Node* copy = new Node(cur->val);
    mapping[cur] = copy;
    tail->next = copy;
    tail = copy;
}
```
第一趟。尾插的骨架和 21-1 完全一样，只是多了一句登记。`Node dummy(0);` 的括号不能省——LeetCode 的 `Node` 只声明了 `Node(int)`，写 `Node dummy;` 编译不过。

这一趟结束后，副本链的 `next` 已经全对，`random` 全是空。

```cpp
for (Node* cur = head; cur != nullptr; cur = cur->next) {
    if (cur->random != nullptr) {
        mapping.at(cur)->random = mapping.at(cur->random);
    }
}
```
第二趟。读法是从右往左：`cur->random` 是原链里的目标结点，`mapping.at(...)` 把它换成对应的副本，然后赋给 `mapping.at(cur)`（即 `cur` 的副本）的 `random`。

判空是必须的。`mapping.at(nullptr)` 会抛 `std::out_of_range`；换成 `mapping[nullptr]` 不抛异常，但会悄悄往 map 里插一个 `nullptr → nullptr`，这种「查询顺手改容器」的行为正是 `operator[]` 最容易咬人的地方。

```cpp
return dummy.next;
```
空链表时 `dummy.next` 本来就是空，无需特判。

## 为什么必须两趟

第一趟走到结点 A 时，A 的 `random` 可能指向后面的结点 E，而 E 的副本还没被创建。想在一趟里搞定，就得在遇到 E 时「按需创建」并记下来，代码会变成到处判断「这个结点的副本存不存在」：

```cpp
if (mapping.count(cur->random) == 0) mapping[cur->random] = new Node(cur->random->val);
```

能写，但比两趟版本乱得多。**先建索引，再连线**是这类拷贝问题的标准做法，图的深拷贝（Clone Graph）也是这个套路。

## 进阶：O(1) 额外空间

官方 hints 指向的解法，把副本交错插进原链，用「位置关系」代替 map：

```cpp
// 1. A -> A' -> B -> B' -> ...
for (Node* cur = head; cur != nullptr; cur = cur->next->next) {
    Node* copy = new Node(cur->val);
    copy->next = cur->next;
    cur->next = copy;
}
// 2. A' 的 random 就是 A 的 random 的下一个
for (Node* cur = head; cur != nullptr; cur = cur->next->next) {
    if (cur->random != nullptr) cur->next->random = cur->random->next;
}
// 3. 把两条链拆开，原链要恢复原状
Node newDummy(0);
Node* tail = &newDummy;
for (Node* cur = head; cur != nullptr; cur = cur->next) {
    tail->next = cur->next;
    tail = tail->next;
    cur->next = cur->next->next;
}
return newDummy.next;
```

三趟扫描，不用 map，额外空间 O(1)（返回值不算）。核心恒等式是第二步那一行：`A->random` 是某个原结点 X，而 `X->next` 此刻正是 `X'`，也就是 A' 该指向的副本。

代价是必须临时破坏原链再恢复，写错一个 `next` 就全乱。面试里能说出思路即可，参考解仍用 map 版。

## 复杂度

参考解时间 O(n)，额外空间 O(n)（map 里 n 条记录）。进阶解时间 O(n)，额外空间 O(1)。

## exercise 答案要点

- ex1：第一趟 `pos[cur] = i; ++i;`，第二趟 `cur->random == nullptr ? -1 : pos.at(cur->random)`。这个函数其实就是 LeetCode 打印这类链表用的格式。
- ex2：`Node* copy = new Node(cur->val); mapping[cur] = copy;` 加上尾插两行。`mapping` 是引用形参，写进去的内容调用方看得见。
