class Solution {
public:
    int minimumDifference(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());

        if (k == 1) {
            return 0;
        }

        int l = 0;
        int r = k -1;
        int mini = INT_MAX;

        while(r < nums.size()){
            int low = nums[l];
            int high = nums[r];

            if(abs(low - high) < mini){
                mini = abs(low-high);
            }
            l++;
            r++;
        }

        return mini;
    }
};