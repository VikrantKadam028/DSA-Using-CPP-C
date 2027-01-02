class Solution {
public:
    int secondHighest(string s) {
        set<int> st;
        vector<int> nums;
        for (char c : s) {
            if (!isalpha(c)) {
                st.insert(c - '0');
            }
        }

        for (auto it : st) {
            nums.push_back(it);
        }
        int n = nums.size();
        sort(nums.begin(), nums.end());
        return nums.size() >= 2 ? nums[n - 2] : -1;
    }
};