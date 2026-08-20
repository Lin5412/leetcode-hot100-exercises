// Exercise 45-2  --  the layers, i.e. why the greedy is allowed
//
// Think of the indices as a graph and run a BFS in your head. Layer 0 is
// {index 0}. Layer 1 is every index you can reach with one jump. Layer 2 is
// every index reachable with two jumps, and so on. The minimum number of jumps
// to the last index is simply the number of the layer it first appears in.
//
// The useful fact, and the whole reason this problem is greedy rather than a
// search: each layer is a CONTIGUOUS RANGE of indices [lo, hi]. If you can reach
// index 7 in two jumps, you can also reach 6, 5, ... in at most two jumps, since
// a jump may be shorter than the maximum. So a layer needs no set and no queue:
// two integers describe it completely, and the next layer is
//
//     newHi = farthestFrom(nums, lo, hi)      // exercise 1
//     newLo = hi + 1                          // indices <= hi are older layers
//
// This exercise returns hi for every layer, clamped to the last index so the
// numbers stay readable. The answer to the original problem is then the number
// of layers -- but the solution will not build this vector at all; it will do
// the same walk in a single pass. Build it once here to see the structure.
//
// TIPS
//   int n = (int)nums.size();
//   vector<int> layers;
//   int lo = 0;
//   int hi = 0;
//   while (hi < n - 1) { ... layers.push_back(nxt); ... }
//   int nxt = min(reach, n - 1);       clamp, so the numbers stay inside the array
//   layers.push_back(nxt);
//   Copy farthestFrom from exercise 1 into this file, or inline the loop; both are
//   fine. n == 1 must return an empty vector -- you are already at the end, and
//   the while loop gives that for free.
//   Every test below can reach the end, so the loop always makes progress. (On
//   an array that cannot, e.g. {0, 1}, this loop would spin forever; problem 55
//   is exactly about that case.)

#include "check.h"

// Task: return the farthest index reachable after 1 jump, after 2 jumps, ...
// stopping as soon as the last index is covered. Clamp every entry to n - 1.
//   {2, 3, 1, 1, 4} -> [2, 4]      one jump reaches index 2, two jumps reach 4
//   {1, 1, 1}       -> [1, 2]
//   {7}             -> []          already at the end
vector<int> jumpLayers(const vector<int>& nums) {
    // TODO: walk layer by layer, recording each layer's right edge
    // >>>
    int n = (int)nums.size();
    vector<int> layers;
    int lo = 0;
    int hi = 0;
    while (hi < n - 1) {
        int reach = 0;
        for (int i = lo; i <= hi; ++i) {
            reach = max(reach, i + nums[i]);
        }
        int nxt = min(reach, n - 1);
        layers.push_back(nxt);
        lo = hi + 1;
        hi = nxt;
    }
    return layers;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(jumpLayers(vector<int>({2, 3, 1, 1, 4})), vector<int>({2, 4}));
    EXPECT_EQ(jumpLayers(vector<int>({2, 3, 0, 1, 4})), vector<int>({2, 4}));
    EXPECT_EQ(jumpLayers(vector<int>({1, 1, 1})), vector<int>({1, 2}));
    EXPECT_EQ(jumpLayers(vector<int>({7})), vector<int>({}));

    // One big jump covers everything; the entry is clamped to the last index.
    EXPECT_EQ(jumpLayers(vector<int>({5, 1, 1})), vector<int>({2}));

    EXPECT_EQ(jumpLayers(vector<int>({1, 2, 1, 1, 1})), vector<int>({1, 3, 4}));
    EXPECT_EQ(jumpLayers(vector<int>({4, 1, 1, 3, 1, 1, 1})), vector<int>({4, 6}));
    EXPECT_EQ(jumpLayers(vector<int>({1, 1, 1, 1})), vector<int>({1, 2, 3}));
    CHECK_REPORT();
}
