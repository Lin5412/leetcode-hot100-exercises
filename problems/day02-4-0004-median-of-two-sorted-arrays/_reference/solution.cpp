// 4. Median of Two Sorted Arrays
// https://leetcode.com/problems/median-of-two-sorted-arrays/
//
// Fill in the method body, run `.\tools\run.ps1 4 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode. The two
// private helpers go with it.
//
// Three things exercise 3 did not do for you:
//   - make nums1 the shorter array before searching (the precondition);
//   - turn the cut you found into the median, which depends on the parity of
//     m + n, exactly as in exercise 1;
//   - for an even total, the median averages the largest value on the left with
//     the smallest value on the right, and those two values are the max / min of
//     a pair, not of the whole arrays.

#include "check.h"

class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        // TODO: shorter array first, exercise 3's search, exercise 1's parity split
        // >>>
        if (nums1.size() > nums2.size()) return findMedianSortedArrays(nums2, nums1);
        int m = (int)nums1.size(), n = (int)nums2.size();
        int half = (m + n + 1) / 2;
        int lo = 0, hi = m;
        while (lo <= hi) {
            int i = lo + (hi - lo) / 2;
            int j = half - i;
            int aLeft = leftMax(nums1, i), aRight = rightMin(nums1, i);
            int bLeft = leftMax(nums2, j), bRight = rightMin(nums2, j);
            if (aLeft > bRight) {
                hi = i - 1;
            } else if (bLeft > aRight) {
                lo = i + 1;
            } else if ((m + n) % 2 == 1) {
                return max(aLeft, bLeft);
            } else {
                return (max(aLeft, bLeft) + min(aRight, bRight)) / 2.0;
            }
        }
        return 0.0;
        // <<<
        // STUB: return 0.0;
    }

private:
    int leftMax(const vector<int>& v, int i) {
        return (i == 0) ? INT_MIN : v[i - 1];
    }

    int rightMin(const vector<int>& v, int i) {
        return (i == (int)v.size()) ? INT_MAX : v[i];
    }
};

int main() {
    Solution s;
    vector<int> a1 = {1, 3}, b1 = {2};
    EXPECT_EQ(s.findMedianSortedArrays(a1, b1), 2.0);
    vector<int> a2 = {1, 2}, b2 = {3, 4};
    EXPECT_EQ(s.findMedianSortedArrays(a2, b2), 2.5);
    vector<int> a3 = {}, b3 = {1};
    EXPECT_EQ(s.findMedianSortedArrays(a3, b3), 1.0);
    vector<int> a4 = {2}, b4 = {};
    EXPECT_EQ(s.findMedianSortedArrays(a4, b4), 2.0);
    vector<int> a5 = {1, 2, 3, 4, 5}, b5 = {6, 7, 8};
    EXPECT_EQ(s.findMedianSortedArrays(a5, b5), 4.5);
    vector<int> a6 = {5, 6, 7}, b6 = {1, 2, 3, 4};
    EXPECT_EQ(s.findMedianSortedArrays(a6, b6), 4.0);
    vector<int> a7 = {1, 1, 1}, b7 = {1, 1, 1};
    EXPECT_EQ(s.findMedianSortedArrays(a7, b7), 1.0);
    vector<int> a8 = {-5, -3}, b8 = {-2, 0, 4};
    EXPECT_EQ(s.findMedianSortedArrays(a8, b8), -2.0);
    CHECK_REPORT();
}
