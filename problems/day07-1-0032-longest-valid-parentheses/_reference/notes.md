# 32 参考解讲解

做完题再看。

## 参考解：标记 + 最长连续段

两趟扫描，各自都很短：

1. 用下标栈把所有能配对的 `(` 和 `)` 的位置标成 1。
2. 求最长的连续 1 段。

```cpp
int n = (int)s.size();
vector<int> flag(n, 0);
stack<int> openIdx;
for (int i = 0; i < n; ++i) {
    if (s[i] == '(') {
        openIdx.push(i);
    } else if (!openIdx.empty()) {
        flag[openIdx.top()] = 1;
        openIdx.pop();
        flag[i] = 1;
    }
}
```
遇到 `)` 而栈空，说明这个右括号永远配不上，直接跳过（它的 flag 保持 0，天然成为一道分隔线）。扫完后仍留在栈里的是配不上的左括号，flag 也还是 0。

```cpp
int best = 0;
int run = 0;
for (int i = 0; i < n; ++i) {
    if (flag[i] == 1) {
        ++run;
        if (run > best) best = run;
    } else {
        run = 0;
    }
}
return best;
```

**为什么「最长连续 1 段」就是答案**：一个子串合法，当且仅当它内部每个字符都在这次匹配里被配上了对，且配对的伙伴也在子串内。栈匹配是最左优先的，配对区间要么嵌套要么并列，永远不会交叉出去，所以「一段连续的已配对字符」正好就是一个合法子串，反之亦然。

时间 O(n)，空间 O(n)。

## 官方口味的栈解法（更短，等价）

```cpp
stack<int> st;
st.push(-1);                       // 哨兵：最近一个「不可用位置」
int best = 0;
for (int i = 0; i < (int)s.size(); ++i) {
    if (s[i] == '(') {
        st.push(i);
    } else {
        st.pop();
        if (st.empty()) {
            st.push(i);            // 这个 ')' 成为新的分隔点
        } else {
            best = max(best, i - st.top());
        }
    }
}
return best;
```
栈底始终是「上一个把序列切断的位置」，所以 `i - st.top()` 直接就是以 i 结尾的合法长度。它比参考解短，但那个 -1 哨兵和 pop 后再判空的顺序很容易写错；先掌握两趟版本，再理解这一版。

## DP 解法（exercise 5 的规则套一层循环）

```cpp
int n = (int)s.size();
vector<int> dp(n, 0);
int best = 0;
for (int i = 1; i < n; ++i) {
    if (s[i] == ')') {
        if (s[i - 1] == '(') {
            dp[i] = 2 + (i >= 2 ? dp[i - 2] : 0);
        } else {
            int k = i - dp[i - 1] - 1;
            if (k >= 0 && s[k] == '(') {
                dp[i] = dp[i - 1] + 2 + (k >= 1 ? dp[k - 1] : 0);
            }
        }
    }
    if (dp[i] > best) best = dp[i];
}
return best;
```

- 状态：`dp[i]` = 以 i 结尾的最长合法子串长度。以 `(` 结尾一定是 0。
- `s[i-1] == '('`：`"...()"`，本地配成一对，再把紧挨着它前面的那段（`dp[i-2]`）接上。
- `s[i-1] == ')'`：`"...((...))"`，i-1 结尾已有长度 `dp[i-1]` 的一段，跳过它去看 `k = i - dp[i-1] - 1`。若那里是 `(`，它和 s[i] 把中间那段包住，再把 k 前面的一段 `dp[k-1]` 接上。
- 答案是 `max(dp[i])`，不是 `dp[n-1]`。

时间 O(n)，空间 O(n)。这版最短，但索引推导最难，属于「见过就会、没见过基本写不出来」的一类。三种解法都写一遍是这一题最好的投资。

## 第三种：左右各扫一遍，O(1) 空间

```cpp
int best = 0, left = 0, right = 0;
for (int i = 0; i < (int)s.size(); ++i) {          // 从左往右
    if (s[i] == '(') ++left; else ++right;
    if (left == right) best = max(best, 2 * right);
    else if (right > left) left = right = 0;
}
left = right = 0;
for (int i = (int)s.size() - 1; i >= 0; --i) {     // 从右往左
    if (s[i] == '(') ++left; else ++right;
    if (left == right) best = max(best, 2 * left);
    else if (left > right) left = right = 0;
}
return best;
```
从左往右只能发现「右括号不过量」的合法段，`"(()"` 这种左括号有剩的会漏掉，所以要反着再扫一遍。O(n) 时间、O(1) 空间，是本题的最优解，但正确性论证比前两种绕。

## exercise 答案要点

- ex1：计数器为负立即 `return false`，循环结束再判 `balance == 0`。
- ex2：`flag[st.top()] = 1;` 之后才 `st.pop();`，顺序反了就取不到值。
- ex3：`run`/`best` 两个变量，遇 0 把 `run` 清零。
- ex4：`vector<int> dp(n, 1);`，`if (v[i] > v[i-1]) dp[i] = dp[i-1] + 1;`
- ex5：四种情况见上面的 DP 代码；三个守卫是 `i >= 2`、`k >= 0`、`k >= 1`。
