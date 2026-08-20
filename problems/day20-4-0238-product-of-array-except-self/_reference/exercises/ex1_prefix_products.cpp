// Exercise 238-1  --  prefix products
//
// out[i] = the product of everything strictly to the LEFT of i.
// out[0] has nothing to its left, and the product of no numbers at all is 1.
//
//   nums =  {1, 2, 3, 4}
//   out  =  {1, 1, 2, 6}
//            |  |  |  +-- 1*2*3
//            |  |  +----- 1*2
//            |  +-------- 1
//            +----------- empty product
//
// One left-to-right pass with a single running variable is enough: no nested loop,
// no re-multiplying a prefix from scratch. The order of the two statements inside
// the loop is the whole trick -- store the running value into out[i] FIRST, and
// only then multiply nums[i] into it, otherwise out[i] would contain nums[i].
//
// TIPS
//   int n = (int)nums.size();
//   vector<int> out(n, 1);        n slots, every one initialised to 1
//   int run = 1;                  the running product, declared OUTSIDE the loop
//   run *= nums[i];               same as run = run * nums[i]
//   for (int i = 0; i < n; ++i) { ... }

#include "check.h"

// Task: return the prefix-product array described above. Same length as nums.
//   prefixProducts({1, 2, 3, 4}) -> {1, 1, 2, 6}
//   prefixProducts({5})          -> {1}
vector<int> prefixProducts(const vector<int>& nums) {
    // TODO: one pass left to right, carrying one running product
    // >>>
    int n = (int)nums.size();
    vector<int> out(n, 1);
    int run = 1;
    for (int i = 0; i < n; ++i) {
        out[i] = run;
        run *= nums[i];
    }
    return out;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(prefixProducts(vector<int>({1, 2, 3, 4})), vector<int>({1, 1, 2, 6}));
    EXPECT_EQ(prefixProducts(vector<int>({5})), vector<int>({1}));
    EXPECT_EQ(prefixProducts(vector<int>({2, 0, 3})), vector<int>({1, 2, 0}));
    EXPECT_EQ(prefixProducts(vector<int>({-1, 1, 0, -3, 3})),
              vector<int>({1, -1, -1, 0, 0}));
    EXPECT_EQ(prefixProducts(vector<int>({})), vector<int>({}));
    CHECK_REPORT();
}
