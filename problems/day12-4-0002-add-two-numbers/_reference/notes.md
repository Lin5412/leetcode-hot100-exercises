# 2 参考解讲解

做完题再看。

## 整体思路

就是竖式加法。数字逆序存放，意味着两条链表的表头都是个位，而进位也是从个位往高位传 —— 遍历方向和进位方向一致，所以只需要一次从头到尾的同步遍历，边加边把结果结点接在新链表尾部。

不要试图「先把链表还原成整数、相加、再拆成链表」：结点最多 100 个，也就是 100 位十进制数，`long long` 只有 19 位。

## 逐段说明

```cpp
ListNode dummy;
ListNode* tail = &dummy;
```
哨兵结点。它是一个栈上的真实结点，值没人看，只有它的 `next` 有用：整条结果链表挂在 `dummy.next` 上。有了它，「接上第一个结点」和「接上第 n 个结点」是同一段代码，不需要 `if (head == nullptr)`。函数返回时 `dummy` 随栈销毁，而它 `new` 出来的后继都还在。

```cpp
while (l1 != nullptr || l2 != nullptr || carry != 0) {
```
三项缺一不可：

- `l1 != nullptr || l2 != nullptr`：两条链表长度可能不同，短的走完了长的还要继续；
- `carry != 0`：两条都走完但还有进位（`99 + 1 = 100`），必须再进一轮把最高位的 1 写出来。

把 `||` 写成 `&&` 是这题最经典的错法，`[9,9,9] + [1]` 会得到 `[0]`。

```cpp
int total = carry;
if (l1 != nullptr) { total += l1->val; l1 = l1->next; }
if (l2 != nullptr) { total += l2->val; l2 = l2->next; }
```
直接把形参 `l1` / `l2` 当游标推进，不必另开变量 —— 它们是按值传进来的指针副本，改它不影响调用方的链表。已经走完的那条自动按 0 参与。

```cpp
tail->next = new ListNode(total % 10);
tail = tail->next;
carry = total / 10;
```
`total` 最大是 9 + 9 + 1 = 19，所以 `total % 10` 是本位、`total / 10` 是 0 或 1。两行「挂上去、走过去」是哨兵写法的固定搭配。

```cpp
return dummy.next;
```
返回第一个真实结点。写成 `return &dummy;` 会把哨兵那个值为 0 的结点也带进答案，而且它是栈上对象，函数返回后就是野指针。

## 复杂度

时间 O(max(m, n))，两条链表各走一遍。除结果链表外只用了常数个指针，额外空间 O(1)。

## 关于 delete

本题 `new` 出来的结点是要返回给调用方的，不能删。LeetCode 的判题机自己负责回收，本地测试里也没有释放（进程结束就还给系统了）—— 测试代码里的泄漏无害，不必为它写清理逻辑。真正需要 `delete` 的是下一题 19，那里删的是从链表里摘下来、确定不再有人引用的结点。

## exercise 答案要点

- ex1：`for (ListNode* cur = head; cur != nullptr; cur = cur->next) ++n;`。`valueAt` 的循环条件是 `cur != nullptr && index > 0`，两个条件的顺序不能反 —— C++ 的 `&&` 是短路求值，先判空指针才安全。
- ex2：`ListNode dummy; ListNode* tail = &dummy;` 遍历原链表，`tail->next = new ListNode(cur->val * 2); tail = tail->next;`，最后 `return dummy.next;`。空链表不需要特判，`dummy.next` 本来就是 `nullptr`。
- ex3：循环条件 `i < (int)a.size() || i < (int)b.size() || carry != 0`，和参考解里的三项完全对应。自查用例 `{9,9} + {1} = {0,0,1}`：结果比两个输入都长。
