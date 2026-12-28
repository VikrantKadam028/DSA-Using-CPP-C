class Solution {
public:
    int romanToInt(string s) {

        int sum = 0;
        unordered_map<char, int> mpp = {{'I', 1},   {'V', 5},   {'X', 10},
                                        {'L', 50},  {'C', 100}, {'D', 500},
                                        {'M', 1000}};
        bool SecAdded = false;
        for (int i = 0; i < s.length() - 1; i++) {

            // for I
            if (SecAdded) {
                SecAdded = false;
                continue;
            }
            if (s[i] == 'I') {
                if (s[i + 1] == 'V') {
                    sum += 4;
                    SecAdded = true;
                } else if (s[i + 1] == 'X') {
                    sum += 9;
                    SecAdded = true;
                } else {
                    sum += 1;
                }
            }

            // for X
            else if (s[i] == 'X') {
                if (s[i + 1] == 'L') {
                    sum += 40;
                    SecAdded = true;
                } else if (s[i + 1] == 'C') {
                    sum += 90;
                    SecAdded = true;
                } else {
                    sum += 10;
                }
            }

            // for C
            else if (s[i] == 'C') {
                if (s[i + 1] == 'D') {
                    sum += 400;
                    SecAdded = true;
                } else if (s[i + 1] == 'M') {
                    sum += 900;
                    SecAdded = true;
                } else {
                    sum += 100;
                }
            } else {
                sum += mpp[s[i]];
            }
        }

        if (!SecAdded) {
            sum += mpp[s[s.length() - 1]];
        }

        return sum;
    }
};