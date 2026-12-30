class Solution {
public:
    int countWords(vector<string>& words1, vector<string>& words2) {
        set<string> st;
        unordered_map<string, int> mpp1;
        unordered_map<string, int> mpp2;

        for (string s : words1) {
            mpp1[s]++;
        }

        for (string s : words2) {
            mpp2[s]++;
        }

        for (string s : words1) {
            if (mpp1[s] == 1 && mpp2[s] == 1) {
                st.insert(s);
            }
        }

        for (string s : words2) {
            if (mpp1[s] == 1 && mpp2[s] == 1) {
                st.insert(s);
            }
        }

        return st.size();
    }
};