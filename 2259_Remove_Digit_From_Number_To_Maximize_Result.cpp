class Solution {
public:
    string removeDigit(string number, char digit) {
        int cnt = 0;
        int idx = -1;
        for (int i = 0; i < number.length(); i++) {
            if (number[i] == digit) {
                idx = i;
                cnt++;
            }
        }

        if (cnt == 1) {
            number.erase(idx, 1);
            return number;
        }

        string maxi = "";
        for (int i = 0; i < number.length(); i++) {
            if (number[i] == digit) {
                string temp = number;

                temp.erase(i, 1);
                if (temp > maxi) {
                    maxi = temp;
                }
            }
        }

        return maxi;
    }
};