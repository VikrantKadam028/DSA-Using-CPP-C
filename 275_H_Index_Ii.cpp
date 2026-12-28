class Solution {
public:
    int hIndex(vector<int>& citations) {
        int n = citations.size();

        int h = 0;

        priority_queue<int, vector<int>, greater<int>> pq;

        for (int n : citations) {
            pq.push(n);
        }

        while (!pq.empty()) {
            while (pq.top() < h && !pq.empty()) {
                pq.pop();
            }

            if (pq.size() < h) {
                break;
            }
            h++;
        }

        return h - 1;
    }
};