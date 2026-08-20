# 49 参考解讲解

做完题再看。

## 整体思路

「分组」这类问题的通法：为每个元素找一个**规范形式（canonical form）**，同组的元素规范形式相同、异组的必不同，然后用哈希表按规范形式分桶。本题的规范形式就是把字母排序后的串。

## 逐段说明

```cpp
unordered_map<string, vector<string>> groups;
for (const string& s : strs) {
    string key = s;
    sort(key.begin(), key.end());
    groups[key].push_back(s);
}
```
`string key = s;` 是拷贝，排序动的是 `key`，`s` 保持原样存进结果——这是本题最容易出错的一行。范围 for 用 `const string&` 而不是 `string`，避免每轮多拷一次。

`groups[key].push_back(s)` 依赖 `operator[]` 的静默插入：key 第一次出现时它默认构造一个空的 `vector<string>` 并返回引用，紧接着 `push_back`。在 #1 里这个副作用是坑，在这里它正好是想要的行为，省掉了「先 count 再决定 insert」的分支。

```cpp
vector<vector<string>> out;
for (auto& kv : groups) {
    out.push_back(kv.second);
}
return out;
```
遍历 map 的标准写法。`kv` 的类型是 `pair<const string, vector<string>>`，`kv.first` 是 key，`kv.second` 是桶。C++17 也可以写 `for (auto& [key, bucket] : groups) out.push_back(bucket);`，完全等价，只是把两半提前命名了。

想省掉最后这次整桶拷贝可以写 `out.push_back(std::move(kv.second));`（移动语义），本题规模下没必要。

## 复杂度

设 n 个串、最长 k。每个串排序 O(k log k)，总时间 O(n · k log k)；哈希表里存了所有串，空间 O(n · k)。

## 另一种 key

不排序也能造规范形式：统计 26 个字母的出现次数，拼成形如 `"1#0#2#..."` 的串，或者直接用 `array<int,26>` 配自定义哈希。单个 key 的构造是 O(k + 26)，总时间降到 O(n · k)。当 k 很大时值得，本题 k ≤ 100，排序写法更短更不容易写错。

## exercise 答案要点

- ex1：`string t = s; sort(t.begin(), t.end()); return t;`；`isAnagram` 一行 `return sortedKey(a) == sortedKey(b);`。
- ex2：`groups[keys[i]].push_back(items[i]);`，然后 `for (auto& kv : groups) out.push_back(kv.second);`。
