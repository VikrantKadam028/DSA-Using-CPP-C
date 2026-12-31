class Solution {
public:
    pair<int, int> solve(int a, int b) {
        if (a == 0 && b == 0) {
            return {0, 0};
        } else if (a == 0 && b == 1) {
            return {1, 0};
        } else if (a == 1 && b == 0) {
            return {1, 0};
        } else if (a == 1 && b == 1) {
            return {0, 1};
        }
        return {-1, -1};
    }
    string addBinary(string a, string b) {
        if (a.length() > b.length()) {
            string temp = b;
            string newStr = "";
            int zeros_cnt = a.length() - b.length();
            while (zeros_cnt--) {
                newStr += to_string(0);
            }
            newStr += b;
            b = newStr;
        } else if (b.length() > a.length()) {
            string temp = a;
            string newStr = "";
            int zeros_cnt = b.length() - a.length();
            while (zeros_cnt--) {
                newStr += to_string(0);
            }
            newStr += a;
            a = newStr;
        }

        string result = "";
        int carry = 0;
        for (int i = a.length() - 1; i >= 0; i--) {
            pair<int, int> sc;
            if (a[i] == '1' && b[i] == '1') {
                sc = solve(1, 1);
                if (carry == 1) {
                    int sum = sc.first;
                    sc = solve(sum, 1);
                    carry = 1;
                }
                carry = 1;
                result += to_string(sc.first);

            } else if (a[i] == '0' && b[i] == '1') {
                sc = solve(0, 1);
                if (carry == 1) {
                    int sum = sc.first;
                    sc = solve(sum, 1);
                    carry = sc.second;
                }
                carry = sc.second;
                result += to_string(sc.first);
            } else if (a[i] == '1' && b[i] == '0') {
                sc = solve(1, 0);
                if (carry == 1) {
                    int sum = sc.first;
                    sc = solve(sum, 1);
                    carry = sc.second;
                }
                carry = sc.second;
                result += to_string(sc.first);
            } else if (a[i] == '0' && b[i] == '0') {
                sc = solve(0, 0);

                if (carry == 1) {
                    int sum = sc.first;
                    sc = solve(sum, 1);
                    carry = sc.second;
                }
                carry = sc.second;
                result += to_string(sc.first);
            }
        }

        if (carry == 1) {
            result += to_string(1);
        }
        reverse(result.begin(), result.end());

        return result;
    }
};