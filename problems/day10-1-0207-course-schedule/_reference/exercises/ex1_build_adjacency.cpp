// Exercise 207-1  --  turn an edge list into an adjacency list
//
// The input is a list of pairs, which is a fine way to STORE a graph and a
// useless way to WALK one: answering "what comes after course 3?" would mean
// scanning all 5000 pairs. So the first line of almost every graph problem is
// the same: build an adjacency list.
//
//     vector<vector<int>> adj(numCourses);
//
// That is numCourses empty vectors, one per node, indexed by node number. No
// second argument is needed; a vector<int> starts out empty.
//
// DIRECTION, and this is the one thing to get right here. prerequisites[i] is
// {a, b} meaning "b must be taken before a". The arrow therefore points
//
//     b  ->  a          "finishing b unlocks a"
//
// so the pair {a, b} contributes adj[b].push_back(a), with the SECOND number as
// the row index. Writing it the other way round produces a graph that is the
// exact reverse of the one you want; it still has a cycle exactly when the right
// one does, so this problem happens to forgive it, but the next graph problem
// will not.
//
// TIPS
//   vector<vector<int>> adj(numCourses);
//   for (const vector<int>& p : prerequisites) { ... }
//       range for over a vector of vectors; take it by const reference so no
//       copy is made. p[0] is a, p[1] is b.
//   adj[p[1]].push_back(p[0]);
//   return adj;

#include "check.h"

// Task: build the adjacency list of the "unlocks" graph. Keep the neighbours of
// a node in the order the pairs appear in the input.
//   buildAdjacency(2, {{1, 0}})          -> [[1], []]
//   buildAdjacency(3, {{1, 0}, {2, 0}})  -> [[1, 2], [], []]
vector<vector<int>> buildAdjacency(int numCourses,
                                   const vector<vector<int>>& prerequisites) {
    // TODO: one row per course, one push_back per pair
    // >>>
    vector<vector<int>> adj(numCourses);
    for (const vector<int>& p : prerequisites) {
        adj[p[1]].push_back(p[0]);
    }
    return adj;
    // <<<
    // STUB: return {};
}

int main() {
    vector<vector<int>> e1 = {{1, 0}};
    vector<vector<int>> want1 = {{1}, {}};
    EXPECT_EQ(buildAdjacency(2, e1), want1);

    vector<vector<int>> e2 = {{1, 0}, {2, 0}};
    vector<vector<int>> want2 = {{1, 2}, {}, {}};
    EXPECT_EQ(buildAdjacency(3, e2), want2);

    vector<vector<int>> e3 = {{1, 0}, {0, 1}};
    vector<vector<int>> want3 = {{1}, {0}};
    EXPECT_EQ(buildAdjacency(2, e3), want3);

    vector<vector<int>> e4 = {{1, 0}, {2, 1}, {3, 2}};
    vector<vector<int>> want4 = {{1}, {2}, {3}, {}};
    EXPECT_EQ(buildAdjacency(4, e4), want4);

    // No prerequisites at all: still one empty row per course.
    vector<vector<int>> e5;
    vector<vector<int>> want5 = {{}, {}, {}};
    EXPECT_EQ(buildAdjacency(3, e5), want5);
    CHECK_REPORT();
}
