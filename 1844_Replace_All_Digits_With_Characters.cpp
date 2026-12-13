class Solution {
public:
    string replaceDigits(string s) {
        int n = s.length();

        char prevChar = s[0];
        for (int i = 1; i < n; i++) {
            if (!isalpha(s[i])) {
                int num = s[i] - '0';
                int no = prevChar - 'A';
                no += num;
                char next = no + 'A';
                s[i] = next;
            }
            prevChar = s[i];
        }

        return s;
    }
};