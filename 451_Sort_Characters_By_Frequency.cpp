class Solution {
public:
    string frequencySort(string s) {
        string result = "";
        unordered_map<char, int> mpp;

        for (char c : s) {
            mpp[c]++;
        }

        priority_queue<pair<int, char>> pq;

        for (auto& it : mpp) {
            pq.push({it.second, it.first});
        }

        while (!pq.empty()) {
            auto it = pq.top();
            pq.pop();

            while (it.first--) {
                result += it.second;
            }
        }

        return result;
    }
};