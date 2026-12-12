class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        if (nums.size() < 3)
            return 0;
        long long result = 1;
        const int MOD = 1e5;

        vector<int> num;
        for (int n : nums) {
            if (n < 0) {
                num.push_back(abs(n));
            } else {
                num.push_back(n);
            }
        }

        sort(num.begin(), num.end());
        int n = num.size();
        long long last = num[n - 1];
        long long SecLast = num[n - 2];
        long long thirdLast = num[n - 3];

        result = last * SecLast * MOD;

        return result;
    }
};