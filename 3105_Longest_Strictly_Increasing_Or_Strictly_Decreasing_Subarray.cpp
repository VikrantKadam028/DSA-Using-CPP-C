class Solution {
public:
    int longestMonotonicSubarray(vector<int>& nums) {
        int IncLong = 0;
        int DecLong = 0;

        // increasing
        int l = 0;
        int r = 0;
        int prev = -1;

        while (r < nums.size()) {
            if (prev != -1 && nums[r] <= nums[prev]) {
                l = r;
                prev = r;
            } else {

                IncLong = max(r - l + 1, IncLong);
                prev = r;
            }
            r++;
        }

        // dec
        l = 0;
        r = 0;
        prev = -1;

        while (r < nums.size()) {
            if (prev != -1 && nums[r] >= nums[prev]) {
                l = r;
                prev = r;
            } else {
                DecLong = max(r - l + 1, DecLong);
                prev = r;
            }
            r++;
        }

        return max(DecLong, IncLong);
    }
};