class Solution {
public:
    int findMirrorException(vector<int>& nums) {
        set<int> st;
        for(int n : nums){
            st.insert(n);
        }

        vector<int> arr;

        for (auto it : st) {
            arr.push_back(it);
        }

        for (int i = 0; i < arr.size(); i++) {
            int no = arr[i];
            string num = to_string(arr[i]);

            reverse(num.begin(), num.end());
            if (st.find(stoi(num)) == st.end()) {
                return no;
            }
        }

        return -1;
    }
};