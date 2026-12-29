class Solution {
public:
    void solve(int n, string& result) {
        if (n == 1) {
            result += '1';
            return;
        }
        string temp = "";
        for (int i = 0; i < result.size();) {

            char ch = result[i];

            // check for consicu. result[i].
            int len = 0;

            while (i < result.size() && result[i] == ch) {
                len++;
                i++;
            }

            temp += to_string(len);
            temp += ch;
        }

        result = temp;
    }
    string countAndSay(int n) {
        if (n == 1)
            return "1";

        string result = "";

        for (int i = 1; i <= n; i++) {
            solve(i, result);
        }

        return result;
    }
};