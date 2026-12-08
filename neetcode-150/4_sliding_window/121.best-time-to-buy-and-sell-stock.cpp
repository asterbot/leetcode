/*
 * @lc app=leetcode id=121 lang=cpp
 *
 * [121] Best Time to Buy and Sell Stock
 */

#include <bits/stdc++.h>
using namespace std;


// @lc code=start
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        
        int lowestStart=0; // index
        int maxProfit = 0;

        for (int i=1; i<n; ++i){
            maxProfit = max(maxProfit, prices[i] - prices[lowestStart]);
            if (prices[i] < prices[lowestStart]) lowestStart = i;
        }
        return maxProfit;
    }
};
// @lc code=end

