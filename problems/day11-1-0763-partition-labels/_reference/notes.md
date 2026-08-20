# 763 参考解讲解

做完题再看。

## 整体思路

一段的右边界由「段内出现过的字母各自的最后出现位置」共同决定，取最大值。从左往右走，只要还没走到那个最大值，段就不能结束；一旦走到，就必须立刻切——再往右延伸只会让段数变少。

## 逐段说明

```cpp
vector<int> lastPos(26, -1);
for (int i = 0; i < (int)s.size(); ++i) {
    lastPos[s[i] - 'a'] = i;
}
```
一遍扫描建表。因为是从左往右写，同一个字母后面的下标会覆盖前面的，扫完自然留下最后一次的位置，不需要任何比较。`-1` 只是没出现过的哨兵值，本题第二遍扫描只会查到确实出现过的字母，用不到它。

```cpp
int segStart = 0;
int segEnd = 0;
for (int i = 0; i < (int)s.size(); ++i) {
    segEnd = max(segEnd, lastPos[s[i] - 'a']);
    if (i == segEnd) {
        out.push_back(i - segStart + 1);
        segStart = i + 1;
    }
}
```
`segEnd` 是「当前段至少要延伸到哪里」，只增不减，是和前两题同一个累加器模式。`i == segEnd` 成立时，段内所有字母的最后一次出现都已经被走过了，因此把 `[segStart, i]` 切下来不会拆散任何字母。切完把 `segStart` 移到 `i + 1`，`segEnd` 不必重置——它已经等于 `i`，下一轮的 `max` 会立刻被新字母的 `lastPos` 顶上去。

`i == segEnd` 是等号而不是 `>=`：`segEnd` 永远大于等于 `i`（因为 `lastPos[s[i]-'a'] >= i`），所以只可能在相等时切。

## 复杂度

时间 O(n)，两遍线性扫描；空间 O(26)，即 O(1)。

## 一个常见的错误变体

「边扫边建表」是不行的：走到 i 时你还不知道 `s[i]` 后面会不会再出现，切点判断需要未来的信息，必须先把整张表建好。这也是这类题的一般规律——**贪心并不等于只看当前，它常常先花一遍扫描把「未来」预处理成一个可查的量**。

## exercise 答案要点

- ex1：`vector<int> pos(26, -1);`，循环里一行 `pos[s[i] - 'a'] = i;`。需要下标所以必须用下标 for，不能用范围 for。
- ex2：`segEnd = max(segEnd, reach[i]);` 后判 `i == segEnd`，`out.push_back(i - segStart + 1); segStart = i + 1;`。
