class Solution {
public:
    int minOperations(vector<string>& logs) {
        int cnt = 0;

        for (int i = 0; i < logs.size(); i++) {
            if (logs[i] == "./")
                continue;

            if (logs[i] == "../") {

                cnt--;
                if(cnt < 0) cnt = 0;
            } else {
                cnt++;
            }
        }

        return cnt < 0? 0 : cnt;
    }
};