/*
 * @lc app=leetcode id=4 lang=cpp
 *
 * [4] Median of Two Sorted Arrays
 */

#include <bits/stdc++.h>
using namespace std;


// @lc code=start
// NOTE: In a 0-indexed array, the number of elements before A[i] is i
// N odd : A[i] is the median of A iff i==N/2
// N even: (A[i-1]+A[i])/2 is the median of A iff i==N/2
// Now, if we find A[i] we just need to check for whether the total size is even and we get the median

// Question: If A is split into two sorted arrays B,C and we only have B,C, how do we find A[N/2]?
// We need to figure out how many elements in both B (size n) and C (size m) have N/2 elements before them. 
// Let N=m+n and K=N/2

// If we check B[x], we check C[N/2-x] or C[k-x]
// Consider the split:
// B: B[0] B[1] ... B[x-1]   | B[x] ...
// C: C[0] C[1] ... C[k-x-1] | C[k-x] ...
// What makes B[x] or C[k-x] the median
//      ->The elements to the left of the cuts in both cases must be the k smallest elements of A
// if B[x-1]<=C[k-x] and C[k-x-1]<=B[x]:
//      the elements to the left are exactly the k smallest elements
//      the median is min(B[x], C[k-x])
// elif B[x-1] > C[k-x]:
//      move x to the left ("B's cut is too big")
// else:
//      move x to the right ("B's cut is too small")

bool inArrayRange(int index, int length){
    return index>=0 && index<length;
}

class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        int m = nums2.size();

        // Ensure nums1 is the smaller one
        if (m < n){
            swap(nums1, nums2);
            swap(n,m);
        }

        int k = (m+n)/2;

        int start=0; int end=n; // yes we're including n
        while (start <= end){
            int x = (start + end)/2; // this represents the "cut"

            double nums1CutLeft = inArrayRange(x-1, n) ? nums1[x-1] : -INFINITY;
            double nums2CutLeft = inArrayRange(k-x-1, m) ? nums2[k-x-1] : -INFINITY;
            double nums1CutRight = inArrayRange(x, n) ? nums1[x] : INFINITY;
            double nums2CutRight = inArrayRange(k-x, m) ? nums2[k-x] : INFINITY;
            
            // Only 2 comparisons really matter
            bool notMoveLeft = nums1CutLeft <= nums2CutRight;
            bool notMoveRight = nums2CutLeft <= nums1CutRight; 
            
            if (notMoveLeft && notMoveRight){
                // median found!
                if ((m+n)%2 != 0){ // odd case
                    return min(nums1CutRight, nums2CutRight);
                }
                else{ // even case
                    double x1 = min(nums1CutRight, nums2CutRight);
                    double x2 = max(nums1CutLeft, nums2CutLeft);
                    return (x1+x2)/2;
                }
            }
            else if (!notMoveLeft){
                end=x-1;
            }
            else {
                start=x+1;
            }
        }

        return -1; // this will never be hit, I promise
    }
};

// @lc code=end

