class Solution {
public:
    string makeGood(string s) {
        int n = s.length();
        if (n == 1)
            return s;

        stack<char> st;
        int idx = 1;
        st.push(s[0]);
        string result = "";

        while (true) {
            if (idx == n)
                break;
            char ch;
            if (!st.empty()) {
                ch = st.top();

                if ((islower(ch) && isupper(s[idx]) && ch == tolower(s[idx])) ||
                    (isupper(ch) && islower(s[idx]) && tolower(ch) == s[idx])) {
                    st.pop();
                } else {
                    st.push(s[idx]);
                }
            } else {
                st.push(s[idx]);
            }
            idx++;
        }

        while (!st.empty()) {
            result += st.top();
            st.pop();
        }
        reverse(result.begin(), result.end());
        return result;
    }
};