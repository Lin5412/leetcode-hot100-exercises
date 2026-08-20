// Tiny assertion harness shared by every drill and solution file.
// Include it, write EXPECT_* lines in main(), end main() with CHECK_REPORT().
//
// It also carries LeetCode's ListNode / TreeNode definitions and the helpers
// needed to turn a plain vector into one of them and back, so a linked list or
// tree problem can be asserted on with ordinary values:
//
//     ListNode* head = buildList({1, 2, 3});
//     EXPECT_EQ(listToVector(s.reverseList(head)), vector<int>({3, 2, 1}));
//
//     TreeNode* root = buildTree({3, 9, 20, nullopt, nullopt, 15, 7});
//     EXPECT_EQ(s.maxDepth(root), 3);
#ifndef LEETCODE_CHECK_H
#define LEETCODE_CHECK_H

#include <bits/stdc++.h>
using namespace std;

// ---------------------------------------------------------------- node types
// Copied verbatim from the definitions LeetCode comments out in its C++ stubs.

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* left, TreeNode* right)
        : val(x), left(left), right(right) {}
};

// ------------------------------------------------------------- list helpers

inline ListNode* buildList(const vector<int>& v) {
    ListNode dummy;
    ListNode* tail = &dummy;
    for (int x : v) {
        tail->next = new ListNode(x);
        tail = tail->next;
    }
    return dummy.next;
}

// Reads at most `limit` nodes, so a test on an accidentally cyclic list stops
// instead of hanging.
inline vector<int> listToVector(ListNode* head, int limit = 10000) {
    vector<int> out;
    while (head != nullptr && (int)out.size() < limit) {
        out.push_back(head->val);
        head = head->next;
    }
    return out;
}

inline ListNode* nodeAt(ListNode* head, int index) {
    while (head != nullptr && index-- > 0) head = head->next;
    return head;
}

inline void freeList(ListNode* head) {
    while (head != nullptr) {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
}

// ------------------------------------------------------------- tree helpers
// `v` is LeetCode's level order layout: after the root, every non-null node
// contributes its two children to the sequence, and nullopt marks an absent one.

inline TreeNode* buildTree(const vector<optional<int>>& v) {
    if (v.empty() || !v[0].has_value()) return nullptr;
    TreeNode* root = new TreeNode(*v[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* cur = q.front();
        q.pop();
        if (i < v.size()) {
            if (v[i].has_value()) {
                cur->left = new TreeNode(*v[i]);
                q.push(cur->left);
            }
            ++i;
        }
        if (i < v.size()) {
            if (v[i].has_value()) {
                cur->right = new TreeNode(*v[i]);
                q.push(cur->right);
            }
            ++i;
        }
    }
    return root;
}

// Inverse of buildTree, with trailing nullopt trimmed, so two trees can be
// compared as plain vectors.
inline vector<optional<int>> treeToVector(TreeNode* root) {
    vector<optional<int>> out;
    if (root == nullptr) return out;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* cur = q.front();
        q.pop();
        if (cur == nullptr) {
            out.push_back(nullopt);
            continue;
        }
        out.push_back(cur->val);
        q.push(cur->left);
        q.push(cur->right);
    }
    while (!out.empty() && !out.back().has_value()) out.pop_back();
    return out;
}

inline void freeTree(TreeNode* root) {
    if (root == nullptr) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

// ------------------------------------------------------------------- harness

namespace check {

inline int g_pass = 0;
inline int g_fail = 0;

inline string fmt(const string& s) { return "\"" + s + "\""; }
inline string fmt(const char* s) { return fmt(string(s)); }
inline string fmt(bool b) { return b ? "true" : "false"; }
inline string fmt(char c) { return string("'") + c + "'"; }
template <class T, class = enable_if_t<is_arithmetic_v<T>>>
string fmt(T v) { return to_string(v); }
template <class T> string fmt(const vector<T>& v);
template <class A, class B> string fmt(const pair<A, B>& p);
template <class T> string fmt(const optional<T>& o);
inline string fmt(ListNode* head);
inline string fmt(TreeNode* root);

template <class T>
string fmt(const vector<T>& v) {
    string r = "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i) r += ", ";
        r += fmt(v[i]);
    }
    return r + "]";
}

template <class A, class B>
string fmt(const pair<A, B>& p) {
    return "(" + fmt(p.first) + ", " + fmt(p.second) + ")";
}

template <class T>
string fmt(const optional<T>& o) {
    return o.has_value() ? fmt(*o) : string("null");
}

inline string fmt(ListNode* head) { return fmt(listToVector(head)); }
inline string fmt(TreeNode* root) { return fmt(treeToVector(root)); }

template <class T>
vector<T> sorted(vector<T> v) {
    sort(v.begin(), v.end());
    return v;
}

template <class A, class B>
void expect_eq(const A& got, const B& want, int line, const char* expr) {
    if (got == want) { ++g_pass; return; }
    ++g_fail;
    cout << "  FAIL  line " << line << "  " << expr << "\n";
    cout << "        got      " << fmt(got) << "\n";
    cout << "        expected " << fmt(want) << "\n";
}

inline int report(const char* path) {
    string p(path);
    size_t cut = p.find_last_of("/\\");
    string name = (cut == string::npos) ? p : p.substr(cut + 1);
    int total = g_pass + g_fail;
    cout << name << (g_fail == 0 ? "  PASS  " : "  FAIL  ")
         << g_pass << "/" << total << "\n";
    return g_fail == 0 ? 0 : 1;
}

}  // namespace check

#define EXPECT_EQ(got, want) check::expect_eq((got), (want), __LINE__, #got)
#define EXPECT_SET_EQ(got, want) \
    check::expect_eq(check::sorted(got), check::sorted(want), __LINE__, #got " (order-free)")
#define EXPECT_TRUE(cond) check::expect_eq(static_cast<bool>(cond), true, __LINE__, #cond)
#define EXPECT_FALSE(cond) check::expect_eq(static_cast<bool>(cond), false, __LINE__, #cond)
#define CHECK_REPORT() return check::report(__FILE__)

#endif
