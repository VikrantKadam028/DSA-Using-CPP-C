class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int a = 0, b = 0, n = s.size();

        for (char c : t) {
            if (c == s[a]) a++;
            a = max(a, b + 1);
            if (c == s[b]) b++;
            if (a == n) return true;
        }

        return false;
    }
};

//Tackled 977/1000
/*
class Solution {
public:
    bool CheckAlreadySubs(string s, string t) {

        int i = 0, j = 0;

        while (i < s.length() && j < t.length()) {
            if (s[i] == t[j]) {
                i++;
            }
            j++;
        }

        return i == s.length();
    }

    bool canMakeSubsequence(string s, string t) {
        if (s.length() > t.length())
            return false;

        // already a subsequence
        bool isValid = CheckAlreadySubs(s, t);
        if (isValid == true)
            return true;

        // change atmost one char.
        unordered_map<char, int> mpp1;
        unordered_map<char, int> mpp2;
        unordered_map<char, int> temp;

        for (char c : s) {
            mpp1[c]++;
        }

        for (char c : t) {
            mpp2[c]++;
        }

        temp = mpp2;

        int miss_cnt = 0;
        for (int i = 0; i < s.length(); i++) {

            if (mpp2[s[i]] > 0) {
                mpp2[s[i]]--;
            } else {
                miss_cnt++;
            }
        }

        if (miss_cnt == 0)
            return true;

        if (miss_cnt > 1)
            return false;
            
        // check idx missmatch
        map<char, int> mpp3;

        for (int i = 0; i < t.length(); i++) {
            if (mpp3.find(t[i]) == mpp3.end()) {
                mpp3[t[i]] = i;
            }
        }

        char prevChar = s[0];
        for (int i = 1; i < s.length(); i++) {
            char ch = s[i];

            if (mpp3.find(ch) != mpp3.end() &&
                mpp3.find(prevChar) != mpp3.end()) {
                if (mpp3[ch] < mpp3[prevChar]) {
                    return false;
                }
            } else if (mpp3.find(ch) != mpp3.end() &&
                       mpp3.find(prevChar) == mpp3.end()) {
                int idx = mpp3[ch];
                if (idx != 0) {
                    return true;
                } else {
                    return false;
                }
            } else if (mpp3.find(ch) == mpp3.end() &&
                       mpp3.find(prevChar) != mpp3.end()) {
                int idx = mpp3[prevChar];

                if (idx != t.length() - 1 || temp[prevChar] > 1) {
                    return true;
                } else {
                    return false;
                }
            }
            prevChar = ch;
        }

        if (miss_cnt <= 1)
            return true;

        return false;
    }
};

*/