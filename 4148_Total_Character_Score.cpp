class Solution {
public:
    int calculateScore(string word, string chars, vector<int>& limits) {

        unordered_map<char, int> mpp;

        for (char c : word) {
            mpp[c]++;
        }

        int sum = 0;
        for (int i = 0; i < limits.size(); i++) {
            int no = limits[i];
            char ch = chars[i];

            if (mpp[ch] < no) {
                if (mpp.find(ch) == mpp.end()) {
                    sum += 0;
                } else {
                    sum += mpp[ch];
                }

            } else if (mpp[ch] > no) {
                sum += no;
            } else {
                sum += no;
            }
        }

        return sum;
    }
};