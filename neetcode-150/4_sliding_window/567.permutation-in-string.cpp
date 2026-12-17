/*
 * @lc app=leetcode id=567 lang=cpp
 *
 * [567] Permutation in String
 */

#include <bits/stdc++.h>
using namespace std;


// @lc code=start
ostream &operator<<(ostream &out, int* freqs){
    for (int i=0; i<26; ++i) if (freqs[i]>0) out<<static_cast<char>(i+'a')<<":"<<freqs[i]<<", ";
    return out;
}

bool areMapsSame(int* freqs1, int* freqs2){
    // Guaranteed: len(freqs1) == len(freqs2)
    
    for (int i=0; i<26; ++i){
        if (freqs1[i]!=freqs2[i]) return false;
    }
    return true;
}

class Solution {
public:
    bool checkInclusion(string s1, string s2) {
        int n1=s1.length(); int n2=s2.length();
        
        if (n1>n2) return false;

        int s1Frequencies[26] = {0};
        int s2Frequencies[26] = {0};
        for (int i=0; i<n1; ++i){
            s1Frequencies[s1[i]-'a']++;
            s2Frequencies[s2[i]-'a']++;
        }

        // cout<<s1Frequencies<<endl;

        int l=0; int r=n1-1;
        while (r<n2){
            // cout<<"l="<<l<<", r="<<r<<endl;
            // cout<<s2Frequencies<<endl;
            // Idea: this is a fixed window!
            if (areMapsSame(s1Frequencies, s2Frequencies)) return true;

            s2Frequencies[s2[l]-'a']--;
            l++;

            r++;
            if (r<n2) s2Frequencies[s2[r]-'a']++;
        }

        return false;
    }
};
// @lc code=end
