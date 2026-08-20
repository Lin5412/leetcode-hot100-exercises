# LeetCode Hot 100 Exercises

![Language](https://img.shields.io/badge/language-C%2B%2B17-00599C?logo=cplusplus&logoColor=white)
![Problems](https://img.shields.io/badge/problems-100-brightgreen)
![Exercises](https://img.shields.io/badge/exercises-263-blue)
![Schedule](https://img.shields.io/badge/schedule-20%20days%20%C3%97%205-orange)
![Verified](https://img.shields.io/badge/build-zero%20warnings-success)
![License](https://img.shields.io/badge/license-MIT-blue.svg)

> 面向 C++ 初学者的 LeetCode [Top 100 Liked](https://leetcode.com/studyplan/top-100-liked/) 配套练习集。每道原题均被拆解为若干个只考察单一知识点的小练习，先完成小练习，再实现原题。

---

## 设计动机

初次接触算法题时，主要障碍往往并非算法思想本身，而是两者的叠加：既需要判断应当采用何种数据结构，又需要在 C++ 中正确地写出该结构的用法。直接阅读题解会削弱编码手感，长时间独立求解则容易停滞在语法层面。

本仓库采用第三种路径：**将每道原题拆解为 2 至 5 个练习（exercise）**。每个练习仅隔离一个语言构造或一个算法要点，并在文件顶部提供可直接参照的 TIPS，通常数分钟即可完成。依次完成全部练习后，原题的实现过程即简化为一次组装。

以 #17 电话号码的字母组合为例：

| 练习 | 考察点 |
|---|---|
| `ex1_string_vector_api` | `string` 的 `push_back` / `pop_back` 与 `vector<string>` 的 `push_back`，即回溯算法的全部基本操作 |
| `ex2_digit_letters` | 数字至字母的映射：`unordered_map` 的用法，或 `letters[digit - '2']` 这一字符转下标的惯用写法 |
| `ex3_backtrack_groups` | 回溯骨架：choose / explore / un-choose 三段式结构 |

完成上述三项后，`solution.cpp` 所需的工作仅剩接合上述组件并处理空串这一边界情形。

---

## 快速开始

**环境要求**：支持 C++17 的 g++（7.0 以上）。Python 3.8 以上仅在重新生成练习文件或抓取题面时需要，日常练习不依赖。支持 Windows、Linux 与 macOS。

```bash
git clone https://github.com/Lin5412/leetcode-hot100-exercises.git
cd "leetcode-hot100-exercises"
```

首先阅读第一题的说明文档：

```
problems/day01-1-0017-letter-combinations-of-a-phone-number/README.md
```

随后按顺序补全 `exercises/` 目录下各文件中的 `// TODO`，每完成一个即运行一次：

```powershell
# Windows PowerShell
.\tools\run.ps1 17 ex1
```

```bash
# 其他平台，直接调用 g++
mkdir -p build
g++ -std=c++17 -O2 -Wall -I tools problems/day01-1-*/exercises/ex1_*.cpp -o build/ex1 && ./build/ex1
```

未通过的断言会同时报告实际值与期望值：

```
  FAIL  line 35  prefixes("abc")
        got      []
        expected ["a", "ab", "abc"]
ex1_string_vector_api.cpp  FAIL  2/6
```

全部练习通过后，实现 `solution.cpp` 并运行：

```powershell
.\tools\run.ps1 17 solution
```

本地测试通过后，将 `class Solution { ... };` 整体（**不包含文件末尾的 `main` 函数**）提交至 LeetCode。

如需一次运行某题的全部练习与解答，省略第二个参数即可：`.\tools\run.ps1 17`

---

## 目录结构

```
problems/
  day01-1-0017-letter-combinations-of-a-phone-number/
      README.md              中文题意、关键点与练习对照表、复杂度目标、常见错误
      statement_en.md        LeetCode 英文原题、官方提示、官方样例、C++ 函数签名
      exercises/             待补全的练习，每个文件自带 main 函数与断言
      solution.cpp           待补全的原题解答，含本地测试 main 函数
      _reference/            参考解与中文逐段讲解，建议完成练习后再行查阅
tools/
  run.ps1                    编译并运行指定练习、解答或整题
  verify.sh                  批量校验参考解与生成文件
  check.h                    断言框架，另含 ListNode / TreeNode 及其构造工具
  gen.py                     由参考解生成挖空后的练习文件
  fetch.py                   从 LeetCode 公开接口抓取题面
data/
  order.md / order.json      官方 100 题顺序及每题的排期位置
  hot100.json                官方题单原始数据
  raw/                       各题原始接口响应（题面、提示、样例、函数签名）
```

目录名 `day01-1-0017-letter-combinations-of-a-phone-number` 依次表示：第 1 天、当天第 1 题、LeetCode 题号 0017。**题目顺序严格沿用官方 Top 100 Liked 题单，未作重排。**

---

## 学习排期

每日 5 题，共 20 天。完整题目清单见 [data/order.md](data/order.md)。

| Day | 题目 | 分组 | 练习数 | 其中 Hard |
|-----|------|------|--------|-----------|
| 1 | #17 #22 #39 #46 #51 | Backtracking | 14 | 1 |
| 2 | #78 #79 #131 #4 #33 | Backtracking / Binary Search | 13 | 1 |
| 3 | #34 #35 #74 #124 #153 | Binary Search | 12 | 1 |
| 4 | #94 #98 #101 #102 #104 | Binary Tree | 12 | 0 |
| 5 | #105 #108 #114 #199 #226 | Binary Tree | 11 | 0 |
| 6 | #230 #236 #437 #543 #5 | Binary Tree / Dynamic Programming | 13 | 0 |
| 7 | #32 #62 #64 #70 #72 | Dynamic Programming | 19 | 1 |
| 8 | #118 #139 #152 #198 #279 | Dynamic Programming | 15 | 0 |
| 9 | #300 #322 #416 #1143 #200 | Dynamic Programming / Graph | 14 | 0 |
| 10 | #207 #994 #45 #55 #121 | Graph / Greedy | 12 | 0 |
| 11 | #763 #1 #49 #128 #560 | Greedy / Hashing | 13 | 0 |
| 12 | #215 #295 #347 #2 #19 | Heap / Linked Lists | 13 | 1 |
| 13 | #21 #23 #24 #25 #138 | Linked Lists | 11 | 2 |
| 14 | #141 #142 #146 #148 #160 | Linked Lists | 11 | 0 |
| 15 | #206 #234 #48 #54 #73 | Linked Lists / Matrix | 12 | 0 |
| 16 | #240 #3 #76 #239 #438 | Matrix / Sliding Window | 13 | 2 |
| 17 | #20 #84 #155 #394 #739 | Stack | 13 | 1 |
| 18 | #11 #15 #42 #283 #208 | Two Pointers / Trie | 15 | 1 |
| 19 | #31 #41 #53 #56 #75 | Misc | 14 | 1 |
| 20 | #136 #169 #189 #238 #287 | Misc | 13 | 0 |

难度分布：Easy 20 题，Medium 68 题，Hard 12 题。

排期仅为建议。各题目录彼此独立，按分组、按难度或按需选取单题练习均不受影响。

---

## 遇到困难时

本仓库不依赖任何外部答疑渠道，所需信息均包含在文件之中。建议按以下顺序排查：

1. **重读对应练习顶部的 TIPS。** 所需的 STL 语法已逐行列出，算法思路亦一并给出。
2. **查阅该题 `README.md` 中的「关键点与对应 exercise」对照表**，据此定位受阻的具体知识点。
3. **分析断言的失败信息。** 失败的形态往往比失败的数量更具诊断价值：返回值全为空容器，通常意味着递归入口未被调用；结果全部相同，通常意味着循环变量未参与运算；布尔断言全部失败且每项结果恰好相反，则说明返回值的极性写反。
4. **上述途径均无效时，再查阅 `_reference/`。** 该目录包含参考解与逐段中文讲解，过早查阅将使该题失去练习价值。

---

## 版权与许可

题面文本的版权归 LeetCode 所有，本仓库仅出于学习目的抓取与转载。练习、参考解、工具与文档均为原创内容，以 MIT 协议开源，详见 [LICENSE](LICENSE)。

---

## 致谢

题目来源：[LeetCode Top 100 Liked](https://leetcode.com/studyplan/top-100-liked/)。
