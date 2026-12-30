class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        unordered_map<string, int> mpp;

        for (string c : arr) {
            mpp[c]++;
        }
        vector<string> nums;
        for (int i = 0; i < arr.size(); i++) {
            if (mpp[arr[i]] == 1) {
                nums.push_back(arr[i]);
            }
        }

        if (nums.size() >= k) {
            return nums[k-1];
        }

        return "";
    }
};