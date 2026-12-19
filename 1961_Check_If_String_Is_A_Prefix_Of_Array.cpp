class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int idx1 = 0;
        bool isFinished = false;
        for (int i = 0; i < words.size(); i++) {
            if (idx1 == s.length()) {
                isFinished = true;
                break;
            }
            string str = words[i];
            int idx2 = 0;

            for (int j = 0; j < str.length(); j++) {
                if (idx1 == s.length())
                    return false;
                if (s[idx1] != str[idx2]) {
                    return false;
                } else {
                    idx1++;
                    idx2++;
                }
            }
        }

        if (idx1 == s.length()) {
            isFinished = true;
        }

        return isFinished ? true : false;
    }
};