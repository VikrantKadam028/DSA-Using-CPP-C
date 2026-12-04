class Solution {
public:
    bool checkSubarraySum(vector<int>& nums, int k) {
        //GOT TLE
        // int l = 0;
        // int r = 0;

        // vector<int> temp;
        // int sum = 0;
        // while (l < nums.size()) {
        //     temp.push_back(nums[r]);
        //     sum += nums[r];
        //     r++;

        //     if(sum % k == 0 && temp.size() >= 2){
        //         return true;
        //     }

        //     if (r == nums.size()) {
        //         temp.clear();
        //         sum = 0;
        //         l++;
        //         r = l;
        //     }
        // }
        // return false;

        //calculate the sum continuous and check if the rem came any time before, if yes,
        //then calculate the length by r - mpp[rem], if atleast 2 return true;
        map<int, int> mpp;
        mpp[0] = -1;

        int l = 0;
        int r = 0;

        long long sum = 0;
        while(r < nums.size()){
            sum += nums[r];

            int rem = sum % k;

            if(mpp.find(rem) != mpp.end()){
                if(r - mpp[rem] >= 2){
                    return true;
                }
            }
            else {
                mpp[rem] = r;
            }
            r++;
        }

        return false;
    }
};