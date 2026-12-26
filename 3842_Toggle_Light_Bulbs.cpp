class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<int> nums(101, 0);
        nums[0] = -1;

        for (int i = 0; i < bulbs.size(); i++) {
            if (nums[bulbs[i]] == 0) {
                nums[bulbs[i]] = 1;
            } else {
                nums[bulbs[i]] = 0;
            }
        }

        vector<int> vec;
        set<int> st;
        for (int n : bulbs) {
            if (nums[n] == 1) {
                st.insert(n);
            }
        }

        for (auto it : st) {
            vec.push_back(it);
        }

        return vec;
    }
};