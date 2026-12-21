
class Solution {
public:
    string intToRoman(int num) {
        map<int, char> mpp = {{1, 'I'},   {5, 'V'},   {10, 'X'},  {50, 'L'},
                              {100, 'C'}, {500, 'D'}, {1000, 'M'}};

        // if num already exist in mpp , return.
        if (mpp.find(num) != mpp.end()) {
            return string(1, mpp[num]);
        }

        // else convert into a str and reverse.
        string str = to_string(num);
        reverse(str.begin(), str.end());
        num = stoi(str);

        string result = "";

        for (int i = 0; i < str.length(); i++) {
            string ch(1, str[i]);
            int n = i;

            // append zeros
            while (n--) {
                ch += '0';
            }

            if (ch[0] == '0')
                continue;

            // if start with '9' or '4' then we have to take immediate large no
            // from mpp and then subtract and add the corresponding symbol to
            // result.(no need to repeat)
            if (ch[0] == '9' || ch[0] == '4') {
                string temp = "";
                char symbol;
                int val;

                for (auto& it : mpp) {
                    if (it.first > stoi(ch)) {
                        symbol = it.second;
                        val = it.first;
                        break;
                    }
                }

                temp += symbol;
                temp += mpp[val - stoi(ch)];
                result += temp;

            } else {
                // if not start with 9 or 4 ,then find no which is immediate
                // less then og num, subtract and repeat until diff becomes 0.
                int prevVal = -1;
                char prevSym = '\0';

                string temp = "";
                char symbol = '\0';
                int val = 0;

                for (auto& it : mpp) {
                    if (it.first > stoi(ch)) {
                        symbol = prevSym;
                        val = prevVal;
                        break;
                    }

                    prevVal = it.first;
                    prevSym = it.second;
                }

                if (symbol != '\0') {
                    temp += symbol;
                }
                int diff = stoi(ch) - val;

                if (mpp.find(diff) != mpp.end()) {
                    temp += mpp[diff];
                } else {
                    while (diff > 0) {
                        int prevVal = -1;
                        char prevSym = '\0';

                        for (auto& it : mpp) {
                            if (it.first > diff) {
                                break;
                            }

                            prevVal = it.first;
                            prevSym = it.second;
                        }

                        if (prevVal == -1)
                            break;

                        temp += prevSym;
                        diff -= prevVal;
                    }
                }

                reverse(temp.begin(), temp.end());
                result += temp;
            }
        }

        reverse(result.begin(), result.end());
        return result;
    }
};
