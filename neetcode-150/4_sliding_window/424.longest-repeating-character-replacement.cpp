/*
 * @lc app=leetcode id=424 lang=cpp
 *
 * [424] Longest Repeating Character Replacement
 */

#include <bits/stdc++.h>
using namespace std;


// @lc code=start
int highestFrequency(const int* frequencies){
    // guaranteed: frequencies has 26 chars
    int maxFreq=0;
    for (int i=0; i<26; ++i) maxFreq = max(maxFreq, frequencies[i]);
    return maxFreq;
}

class Solution {
public:
    int characterReplacement(string s, int k) {
        int n = s.length();

        int frequencies[26] = {0}; // s is only uppercase english. frequency of character c is at frequencies[c-'A']

        int maxLength=0;
        int l=0; int r=0;
        while (r<n){
            frequencies[s[r]-'A']++;

            int windowLength = r - l + 1;
            int replacements = windowLength - highestFrequency(frequencies);

            while (replacements>k){
                frequencies[s[l]-'A']--;
                ++l;

                windowLength = r-l+1;
                replacements = windowLength - highestFrequency(frequencies);
            }

            maxLength = max(maxLength, windowLength);
            ++r;
        }
        return maxLength;
    }
};
// @lc code=end
