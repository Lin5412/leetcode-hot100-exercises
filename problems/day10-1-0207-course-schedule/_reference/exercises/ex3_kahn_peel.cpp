// Exercise 207-3  --  peeling the graph (Kahn's topological sort)
//
// Both arrays are handed to you here; this exercise is only the loop that consumes
// them. The idea is one sentence: repeatedly take a course whose in-degree has
// reached 0, and tell its successors that one of their prerequisites is done.
//
//     put every node with indeg == 0 into a queue
//     while the queue is not empty:
//         v = pop one node          // v is now "taken"
//         ++removed
//         for every neighbour nxt of v:
//             --indeg[nxt]          // one prerequisite fewer
//             if indeg[nxt] == 0: push nxt
//
// A node is pushed exactly once (only the decrement that hits 0 pushes), so the
// whole loop is O(V + E).
//
// What the answer means: the nodes that never come out are exactly the nodes
// sitting on, or downstream of, a cycle -- their in-degree can never drop to 0
// because the cycle keeps feeding itself. So `removed == number of nodes` is the
// same statement as "the graph is acyclic", which is what the original problem
// asks. You need no explicit cycle detection anywhere.
//
// TIPS
//   int n = (int)indeg.size();
//   queue<int> q;
//   for (int v = 0; v < n; ++v) if (indeg[v] == 0) q.push(v);
//   int v = q.front();
//   q.pop();
//   for (int nxt : adj[v]) { ... }
//       range for over one row of the adjacency list.
//   --indeg[nxt];
//   if (indeg[nxt] == 0) q.push(nxt);
//   `indeg` is passed BY VALUE, so decrementing it is safe: it is your own copy.
//   Call the counter `removed`, not `count`.

#include "check.h"

// Task: how many nodes can be peeled off? (In the original problem the answer is
// "all of them" exactly when every course can be finished.)
//   adj = [[1], []],  indeg = [0, 1]  -> 2      0 unlocks 1
//   adj = [[1], [0]], indeg = [1, 1]  -> 0      a 2-cycle, nothing can start
int removableCourses(const vector<vector<int>>& adj, vector<int> indeg) {
    // TODO: seed the queue with every zero, then peel
    // >>>
    int n = (int)indeg.size();
    queue<int> q;
    for (int v = 0; v < n; ++v) {
        if (indeg[v] == 0) q.push(v);
    }
    int removed = 0;
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        ++removed;
        for (int nxt : adj[v]) {
            --indeg[nxt];
            if (indeg[nxt] == 0) q.push(nxt);
        }
    }
    return removed;
    // <<<
    // STUB: return -1;
}

int main() {
    vector<vector<int>> a1 = {{1}, {}};
    EXPECT_EQ(removableCourses(a1, vector<int>({0, 1})), 2);

    vector<vector<int>> a2 = {{1}, {0}};
    EXPECT_EQ(removableCourses(a2, vector<int>({1, 1})), 0);

    vector<vector<int>> a3 = {{1}, {2}, {3}, {}};
    EXPECT_EQ(removableCourses(a3, vector<int>({0, 1, 1, 1})), 4);

    // A 3-cycle (0 -> 1 -> 2 -> 0) plus two independent nodes.
    vector<vector<int>> a4 = {{1}, {2}, {0}, {}, {}};
    EXPECT_EQ(removableCourses(a4, vector<int>({1, 1, 1, 0, 0})), 2);

    // No edges at all: every node peels off immediately.
    vector<vector<int>> a5 = {{}, {}, {}};
    EXPECT_EQ(removableCourses(a5, vector<int>({0, 0, 0})), 3);

    // 0 -> 1, and 1 <-> 2 is a cycle: 0 and 3 come out, 1 and 2 never do.
    vector<vector<int>> a6 = {{1}, {2}, {1}, {}};
    EXPECT_EQ(removableCourses(a6, vector<int>({0, 2, 1, 0})), 2);

    // A diamond: 0 unlocks 1 and 2, both unlock 3.
    vector<vector<int>> a7 = {{1, 2}, {3}, {3}, {}};
    EXPECT_EQ(removableCourses(a7, vector<int>({0, 1, 1, 2})), 4);
    CHECK_REPORT();
}
