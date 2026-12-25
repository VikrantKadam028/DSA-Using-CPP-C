class Solution {
public:
    int edgeScore(vector<int>& edges) {
        map<int, long long> mpp;
        unordered_map<long long, int> Indexes;

        for (int i = 0; i < edges.size(); i++) {
            if (Indexes.find(edges[i]) == Indexes.end()) {
                Indexes[edges[i]] = i;
            }
        }

        for (int n : edges) {
            mpp[n] = 0;
        }

        for (int i = 0; i < edges.size(); i++) {
            mpp[edges[i]] = mpp[edges[i]] + i;
        }

        int idx = INT_MAX;
        long long maxi = LLONG_MIN;
        int value = -1;
        for (auto& it : Indexes) {
            int val = it.first;
            int Curridx = it.second;
            long long sum = mpp[val];

            if (sum > maxi) {
                maxi = sum;
                idx = Curridx;
                value = val;
            } else if (sum == maxi) {
                value = min(value, val);
            }
        }

        return value;
    }
};