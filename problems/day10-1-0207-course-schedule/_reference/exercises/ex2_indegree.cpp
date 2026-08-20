// Exercise 207-2  --  in-degrees
//
// The in-degree of a node is how many arrows point AT it, i.e. for a course:
// how many prerequisites it is still waiting for. It is the second array every
// topological sort needs, and it is one counter per node:
//
//     vector<int> indeg(numCourses, 0);
//
// With the arrow direction fixed in exercise 1 (pair {a, b} means b -> a), the
// arrow lands on a, so each pair increments indeg[a] -- the FIRST number this
// time. Two arrays, two different index positions: adj is indexed by p[1] and
// indeg by p[0]. Mixing them up is the classic way to lose an hour on this
// problem.
//
// A node with in-degree 0 is a course you can take right now. There must be at
// least one such node, or nothing can ever start.
//
// TIPS
//   vector<int> indeg(numCourses, 0);
//       n elements, all 0. The second argument is the fill value; without it
//       you would get zeros here anyway, but write it, it documents intent.
//   for (const vector<int>& p : prerequisites) { ... }
//   ++indeg[p[0]];
//   return indeg;

#include "check.h"

// Task: return the in-degree of every course.
//   indegreeOf(2, {{1, 0}})         -> [0, 1]
//   indegreeOf(2, {{1, 0}, {0, 1}}) -> [1, 1]
vector<int> indegreeOf(int numCourses, const vector<vector<int>>& prerequisites) {
    // TODO: one counter per course, one increment per pair
    // >>>
    vector<int> indeg(numCourses, 0);
    for (const vector<int>& p : prerequisites) {
        ++indeg[p[0]];
    }
    return indeg;
    // <<<
    // STUB: return {};
}

int main() {
    vector<vector<int>> e1 = {{1, 0}};
    EXPECT_EQ(indegreeOf(2, e1), vector<int>({0, 1}));

    vector<vector<int>> e2 = {{1, 0}, {2, 0}};
    EXPECT_EQ(indegreeOf(3, e2), vector<int>({0, 1, 1}));

    vector<vector<int>> e3 = {{1, 0}, {0, 1}};
    EXPECT_EQ(indegreeOf(2, e3), vector<int>({1, 1}));

    vector<vector<int>> e4 = {{1, 0}, {2, 1}, {3, 2}};
    EXPECT_EQ(indegreeOf(4, e4), vector<int>({0, 1, 1, 1}));

    vector<vector<int>> e5 = {{2, 0}, {2, 1}, {2, 3}};
    EXPECT_EQ(indegreeOf(4, e5), vector<int>({0, 0, 3, 0}));

    vector<vector<int>> e6;
    EXPECT_EQ(indegreeOf(3, e6), vector<int>({0, 0, 0}));
    CHECK_REPORT();
}
