class Solution {
public:
    string resultingString(string s) {
        if (s.empty())
            return "";
        stack<char> st;
        st.push(s[0]);

        for (int i = 1; i < s.length(); i++) {
            if (!st.empty()) {
                char ch = s[i];
                int no = ch - 'a' + 1;
                char newChar = st.top();
                int top_no = newChar - 'a' + 1;

                int first = top_no + 1;
                int sec = top_no - 1;

                if(first > 26) first = 1;
                if (sec < 1) sec = 26;

                if (first == no || sec == no) {
                    st.pop();
                } else {
                    st.push(ch);
                }

            } else {
                st.push(s[i]);
            }
        }

            string result = "";

            while (!st.empty()) {
                char c = st.top();
                st.pop();
                result += c;
            }

            reverse(result.begin(), result.end());
            return result;
        }
    };