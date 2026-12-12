/*
 * @lc app=leetcode id=3 lang=cpp
 *
 * [3] Longest Substring Without Repeating Characters
 */

#include <bits/stdc++.h>
using namespace std;


// @lc code=start

// Invariant: s[l:r-1] contains no duplicates

class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int n = s.length();

        unordered_set<char> seen; // characters between s[l] and s[r-1]

        int longestLength=0;
        int l=0; int r=0;
        while (l<n && r<n){
            auto it = seen.find(s[r]);
            if (it == seen.end()){
                // invariant preserved in next iteration
                seen.insert(s[r]);
                ++r;
            }
            else{
                // invariant not preserved!
                // to preserve it, move l up until s[l]==duplicate
                // and remove everything in s[l] for l<=duplicate.index
                char found = *it;
                while (s[l]!=found){
                    seen.erase(s[l]);
                    ++l;
                }
                seen.erase(s[l]);
                ++l;
            }
            longestLength = max(longestLength, r-l);
        }
        
        return longestLength;
    }
};
// @lc code=end

