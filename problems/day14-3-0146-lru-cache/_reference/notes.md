# 146 参考解讲解

做完题再看。

## 整体思路

两个结构指向同一批结点：

- 一条带哨兵的双向链表维护「谁最近被用过」的顺序，头是最新、尾是最旧；
- 一个 `unordered_map<int, Node*>` 让「按 key 找结点」是 O(1)。

结点里同时存 `key` 和 `value`。存 `value` 是为了 `get` 返回，存 `key` 是为了淘汰时能从被摘掉的结点反查回 `table` 把那条记录也删掉。

## 逐段说明

```cpp
LRUCache(int capacity) {
    cap = capacity;
    head = new Node(0, 0);
    tail = new Node(0, 0);
    head->next = tail;
    tail->prev = head;
}
```
两个哨兵结点的 key/value 永远不被读，随便填。构造完链表是「空」的状态：`head->next == tail`。哨兵一旦建立，之后所有插入摘除都不再需要判空。

```cpp
int get(int key) {
    auto it = table.find(key);
    if (it == table.end()) return -1;
    Node* node = it->second;
    detach(node);
    pushFront(node);
    return node->value;
}
```
`find` 返回迭代器，和 `end()` 比较来判断存在性。不要写 `table[key]`：`operator[]` 在 key 不存在时会插入一条 value 为空指针的记录，紧接着 `->value` 就是空指针解引用。

`detach` + `pushFront` 是「移到最前面」的标准两步。摘下来的结点身上还留着旧的 `prev` / `next`，但 `pushFront` 会把这两个都覆盖掉，所以不需要清理。

```cpp
void put(int key, int value) {
    auto it = table.find(key);
    if (it != table.end()) {
        Node* node = it->second;
        node->value = value;
        detach(node);
        pushFront(node);
        return;
    }
    ...
}
```
已存在的分支必须 `return`。它只改了值和顺序，条数没变，绝不能落到下面的淘汰检查里去。漏掉这个分支（或者漏掉里面的 `detach`/`pushFront`）是这题最典型的错法，而且用官方样例测不出来——官方样例里没有「`put` 一个已存在的 key」这一步，本地 `main` 里的第三组用例专门补了这个。

```cpp
    Node* node = new Node(key, value);
    table[key] = node;
    pushFront(node);
    if ((int)table.size() > cap) {
        Node* lru = tail->prev;
        detach(lru);
        table.erase(lru->key);
        delete lru;
    }
```
新 key：造结点、登记、挂到最前，然后检查是否超容量。

淘汰的四行顺序不能改：`tail->prev` 是最旧的真实结点（有哨兵，所以链表非空时它一定是真实结点）；先从链表里摘掉，再用它身上的 `key` 删掉哈希表记录，最后才 `delete`。把 `delete lru;` 提前一行，`lru->key` 就是读已释放的内存——本地多半照样跑出正确结果，判题机上随机出错，是最难查的一类 bug。

`(int)table.size()` 的强制转换：`size()` 返回 `size_t`（无符号），和 `int` 的 `cap` 直接比较会触发 `-Wall` 的 `-Wsign-compare` 告警。

```cpp
void detach(Node* node) {
    node->prev->next = node->next;
    node->next->prev = node->prev;
}

void pushFront(Node* node) {
    node->next = head->next;
    node->prev = head;
    head->next->prev = node;
    head->next = node;
}
```
`detach` 只有两行，没有任何分支——这就是哨兵换来的东西。没有哨兵的话，这里要讨论「它是不是头」「它是不是尾」四种组合。

`pushFront` 的四行顺序：最后一行会覆盖 `head->next`，所以前面三行里所有用到旧 `head->next` 的（第一行读它，第三行改它的 `prev`）都必须排在前面。把第四行提到第三行前面，第三行就变成了 `node->prev = node`，链表当场断掉。

## 复杂度

`get`：一次哈希查找 + 常数次指针赋值，O(1) 平均。
`put`：同上，O(1) 平均。
空间 O(capacity)：最多 capacity 个结点加同样多的哈希表条目。

哈希表的 O(1) 是**平均**意义的，最坏情况（大量冲突）退化成 O(n)。题目原文写的就是 "O(1) average time complexity"。

## 关于 std::list

C++ 标准库的 `std::list` 就是一条双向链表，用它可以少写 `detach` / `pushFront`：

```cpp
list<pair<int, int>> order;                            // (key, value)
unordered_map<int, list<pair<int, int>>::iterator> table;

// 移到最前面：
order.splice(order.begin(), order, it->second);
// 淘汰：
auto last = order.back();
table.erase(last.first);
order.pop_back();
```
关键点是 `splice` 会把结点整个挪走而**不使迭代器失效**，所以 `table` 里存的迭代器搬家之后依然有效。代码短一半，但要记住 `splice` 的三参数形式和迭代器失效规则。

本题参考解选了手写版，因为你在 CS225 亲手实现过双向链表，手写版能让「为什么必须双向」「哨兵省掉了什么」看得见。两种写法在面试里都完全可以接受，说清楚淘汰时怎么反查 key 更重要。

## 内存

参考解没有写析构函数，结点会泄漏。LeetCode 不检查这个，刷题时也不必写。真要写就是从 `head` 走到 `tail` 逐个 `delete`，并且按 Rule of Three 顺手把拷贝构造和赋值禁掉（这个类持有裸指针，默认拷贝会造成双重释放）。

## exercise 答案要点

- ex1：`detach` 两行、`pushFront` 四行，见上文。断言里那句 `tail->prev->key` 就是淘汰要用的表达式。
- ex2：`auto it = table.find(key); if (it == table.end()) ... else it->second->value`。`dropKey` 里先 `delete it->second;` 再 `table.erase(key);`——哈希表存的是裸指针，`erase` 只删记录不管对象。
- ex3：先线性找到旧位置 `order.erase(order.begin() + i)` 并 `break`，再 `order.insert(order.begin(), key)`，最后 `if ((int)order.size() > capacity) order.pop_back();`。「已存在也要移到最前」就是这里的 `erase` + `insert`。
