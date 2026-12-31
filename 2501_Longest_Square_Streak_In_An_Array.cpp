class Solution {
public:
    int longestSquareStreak(vector<int>& nums) {
        set<int> st;

        for (int n : nums) {
            st.insert(n);
        }

        unordered_map<int, vector<int>> mpp;

        for (int num : st) {
            int og = num;
            mpp[num].push_back(num);

            while (1LL * num * num <= INT_MAX &&
                   st.find(num * num) != st.end()) {
                num = num * num;
                mpp[og].push_back(num);
            }
        }

        int maxi = INT_MIN;
        for (auto& it : mpp) {
            maxi = max(maxi, (int)it.second.size());
        }

        if (maxi < 2) {
            return -1;
        }
        return maxi;
    }
};