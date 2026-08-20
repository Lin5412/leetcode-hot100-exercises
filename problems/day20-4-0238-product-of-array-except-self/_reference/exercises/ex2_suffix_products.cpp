// Exercise 238-2  --  suffix products, i.e. the same pass running backwards
//
// out[i] = the product of everything strictly to the RIGHT of i, and out[n-1] = 1.
//
//   nums =  {1, 2, 3, 4}
//   out  =  {24, 12, 4, 1}
//             |   |   |  +-- empty product
//             |   |   +----- 4
//             |   +--------- 3*4
//             +------------- 2*3*4
//
// TIPS
//   for (int i = n - 1; i >= 0; --i) { ... }      the backward loop
//
//   The loop variable MUST be a signed int here. If you write
//       for (size_t i = n - 1; i >= 0; --i)
//   the condition `i >= 0` is always true for an unsigned type, so the loop never
//   ends: it wraps past zero to a huge number and indexes out of bounds. This is
//   the standard reason `int i` beats `size_t i` in a downward loop.
//
//   Everything else is exercise 1 mirrored: one `int run = 1;` outside the loop,
//   store into out[i] before absorbing nums[i].

#include "check.h"

// Task: return the suffix-product array described above. Same length as nums.
//   suffixProducts({1, 2, 3, 4}) -> {24, 12, 4, 1}
//   suffixProducts({5})          -> {1}
vector<int> suffixProducts(const vector<int>& nums) {
    // TODO: one pass right to left, carrying one running product
    // >>>
    int n = (int)nums.size();
    vector<int> out(n, 1);
    int run = 1;
    for (int i = n - 1; i >= 0; --i) {
        out[i] = run;
        run *= nums[i];
    }
    return out;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(suffixProducts(vector<int>({1, 2, 3, 4})), vector<int>({24, 12, 4, 1}));
    EXPECT_EQ(suffixProducts(vector<int>({5})), vector<int>({1}));
    EXPECT_EQ(suffixProducts(vector<int>({2, 0, 3})), vector<int>({0, 3, 1}));
    EXPECT_EQ(suffixProducts(vector<int>({-1, 1, 0, -3, 3})),
              vector<int>({0, 0, -9, 3, 1}));
    EXPECT_EQ(suffixProducts(vector<int>({})), vector<int>({}));
    CHECK_REPORT();
}
