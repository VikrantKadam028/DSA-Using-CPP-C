class Solution {
public:
    int minDeletion(string s, int k) {
        map<char, int> mpp;
        for (char c : s) {
            mpp[c]++;
        }
        priority_queue < pair<int, char>, vector<pair<int, char>>, greater<pair<int, char>>> pq;

        for (auto& it : mpp) {
            pq.push({it.second, it.first});
        }
        int cnt = 0;

        if (pq.size() <= k)
            return 0;

        if (pq.size() > k) {
            while (pq.size() > k) {
                pair<int, char> temp = pq.top();
                pq.pop();
                cnt += temp.first;
            }
        }

        return cnt;
    }
};