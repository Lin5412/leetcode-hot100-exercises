# 208 参考解讲解

做完题再看。

## 整体思路

三个操作共用一件事：**从根开始，按字符一步一步往下走**。区别只有两点——插入时遇到空边要新建结点，查询时遇到空边就失败；以及走到终点后要不要看 `isEnd`。

把这趟走法提成一个私有函数 `walk`，`search` 和 `startsWith` 就各剩一行，两者的差异被压缩成了一个 `&& node->isEnd`。这是这道设计题最值得学的地方：**先找出三个方法的公共部分**，剩下的差异往往小得惊人。

## 逐段说明

```cpp
struct TrieNode {
    TrieNode* kids[26] = {};
    bool isEnd = false;
};
```
类内初始化（C++11 起）。`= {}` 把 26 个指针值初始化成 `nullptr`，`isEnd` 是 `false`。这样就不用手写构造函数，也不可能忘记初始化——未初始化的指针数组是这道题最恶劣的 bug 来源，它不会立刻崩，而是在某次查询里读到随机地址。

```cpp
private:
    TrieNode root;
```
根结点用**值成员**而不是 `TrieNode* root = new TrieNode();`。好处：构造函数 `Trie() {}` 真的什么都不用做，根永远存在，代码里不会出现「根是不是空」的判断。代价：拿它的地址要写 `&root`。

```cpp
TrieNode* walk(const string& s) {
    TrieNode* node = &root;
    for (char c : s) {
        int k = c - 'a';
        if (node->kids[k] == nullptr) return nullptr;
        node = node->kids[k];
    }
    return node;
}
```
`const string&` 形参：只读，且避免每次调用拷贝一份字符串。返回 `nullptr` 在这里是**正常答案**而不是异常，所以每个调用方都必须先判空。

空串走 0 步，返回根本身——这正确：根代表空串。

```cpp
void insert(string word) {
    TrieNode* node = &root;
    for (char c : word) {
        int k = c - 'a';
        if (node->kids[k] == nullptr) node->kids[k] = new TrieNode();
        node = node->kids[k];
    }
    node->isEnd = true;
}
```
和 `walk` 只差一行：空边不再是死路，而是就地补一个结点。`node->isEnd = true;` 在循环**外**，只对最后一个结点生效。

重复插入同一个单词不会新建任何结点，只是把一个已经是 `true` 的标记再设一次，天然幂等。

```cpp
bool search(string word) {
    TrieNode* node = walk(word);
    return node != nullptr && node->isEnd;
}

bool startsWith(string prefix) {
    return walk(prefix) != nullptr;
}
```
`&&` 短路：`node` 为空时右边不执行，所以这一行同时完成了判空和取值。顺序写反就是空指针解引用。

注意 `insert` / `search` / `startsWith` 的参数是按值传的 `string`——LeetCode 给的签名就是这样，照抄即可；真正在意性能的话改成 `const string&`，行为完全一样。

## 复杂度

- `insert` / `search` / `startsWith`：时间都是 O(L)，L 是这次传入的字符串长度。**与已经存了多少单词无关**——这就是 Trie 的卖点，`unordered_set<string>` 能做到同样的 `search`，但做不到 O(L) 的 `startsWith`。
- 空间：O(总插入字符数 × 26) 个指针。26 个槽哪怕只用一个也要占满，这是定长数组换来的常数时间代价。

## 可以改进但没做的地方

- 用 `unordered_map<char, TrieNode*>` 代替 `kids[26]` 可以省下空槽的空间，代价是每步多一次哈希。本题字符集固定 26 个，数组更好。
- 没有写析构函数。LeetCode 不检查内存泄漏，本地程序退出时操作系统也会回收。真要写就是后序遍历递归 `delete` 每个孩子——你在 CS225 写过同样形状的树析构。

## exercise 答案要点

- ex1：`return node->kids[c - 'a'] != nullptr;`；数孩子就是 26 次循环里统计非空槽。
- ex2：`for (char c : s) { int k = c - 'a'; if (node->kids[k] == nullptr) return nullptr; node = node->kids[k]; }`，循环外 `return node;`。
- ex3：同一趟走法，`if (node->kids[k] == nullptr) node->kids[k] = new TrieNode();`，最后 `node->isEnd = true;`。
