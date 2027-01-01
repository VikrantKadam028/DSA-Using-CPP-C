class Solution {
public:
    int evalRPN(vector<string>& tokens) {
        stack<int> st;

        for (int i = 0; i < tokens.size(); i++) {
            string str = tokens[i];

            if (str != "+" && str != "-" && str != "*" && str != "/") {
                st.push(stoi(str));
            } else {
                int num2 = st.top();
                st.pop();
                int num1 = st.top();
                st.pop();

                if (str == "+") {
                    st.push(num1 + num2);
                } else if (str == "-") {
                    st.push(num1 - num2);
                } else if (str == "*") {
                    st.push(num1 * num2);
                } else {
                    if (num2 == 0)
                        continue;
                    st.push(int(num1 / num2));
                }
            }
        }

        return st.top();
    }
};