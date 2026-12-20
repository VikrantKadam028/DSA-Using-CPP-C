class Solution {
public:
    long long extremumRatioSum(vector<int>& nums) {
        long long ans = 0;
        long long cnt = 1;

        for (int i = 1; i < nums.size(); i++) {
            if (nums[i] == nums[i - 1]) {
                cnt++;
            }
            else {
                ans += (cnt * (cnt + 1)) / 2;
                cnt = 1;
            }
        }

        ans += (cnt * (cnt + 1)) / 2;

        return ans;
    }
};