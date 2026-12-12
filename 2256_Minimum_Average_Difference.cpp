class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();

        vector<int> prefix(n, 0);
        vector<int> suffix(n, 0);

        int total = 1;
        long long sum = 0;
        for (int i = 0; i < n; i++) {
            sum += nums[i];

            prefix[i] = sum / total;
            total++;
        }

        total = 1;
        sum = 0;
        suffix[n - 1] = 0;
        for (int i = n - 2; i >= 0; i--) {
            sum += nums[i+1];

            suffix[i] = sum / total;
            total++;
        }

        int mini = INT_MAX;
        int ans = 0;
        // get mini avg diff
        for (int i = 0; i < n; i++) {
            int left = prefix[i];
            int right = suffix[i];

            double diff = abs(left - right);

            if (diff < mini) {
                mini = diff;
                ans = i;
            }
        }

        return ans;
    }
};