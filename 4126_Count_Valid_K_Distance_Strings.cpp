class Solution {
public:
    int countValidStrings(int n, int k) {
        int len = n - k;
        int MOD = 1e9 + 7;
        long long sum = 1;

        while(k--){
            sum =  (sum * 26) % MOD ;
        }

        while(len--){
            sum =  (sum * 25) % MOD;
        }

        return sum;
    }
};