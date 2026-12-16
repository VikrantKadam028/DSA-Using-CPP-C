class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();

        int l = 0;
        int r = 0;

        int zero_cnt = 0;
        int maxLen = INT_MIN;

        while (r < nums.size()) {
            if (nums[r] == 0)
                zero_cnt++;

            while (zero_cnt > 1) {
                if (nums[l] == 0)
                    zero_cnt--;
                l++;
            }

            maxLen = max(maxLen, r - l);
            r++;
        }

        return maxLen == INT_MIN ? 0 : maxLen;
    }
};