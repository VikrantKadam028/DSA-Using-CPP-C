class Solution {
public:
    bool flowerDiffThenNeigh(vector<vector<int>>& adj, vector<int>& result,
                             int curr, int currFlower) {
        for (int i = 0; i < adj[curr].size(); i++) {
            if (currFlower == result[adj[curr][i]]) {
                return false;
            }
        }
        return true;
    }
    bool AssignFlowers(vector<vector<int>>& adj, vector<int>& result,
                       int totalFlowers, int totalGardens, int totalAssigned,
                       int curr) {
        if (totalAssigned == totalGardens) {
            return true;
        }

        for (int i = 1; i <= totalFlowers; i++) {
            if (flowerDiffThenNeigh(adj, result, curr, i)) {
                result[curr] = i;
                totalAssigned++;

                if (AssignFlowers(adj, result, totalFlowers, totalGardens,
                                  totalAssigned, curr + 1)) {
                    return true;
                };

                result[curr] = -1;
                totalAssigned--;
            }
        }
        return false;
    }
    vector<int> gardenNoAdj(int n, vector<vector<int>>& paths) {

        vector<vector<int>> adj(n + 1);

        for (int i = 0; i < paths.size(); i++) {
            int first = paths[i][0];
            int sec = paths[i][1];

            adj[first].push_back(sec);
            adj[sec].push_back(first);
        }

        int totalFlowers = 4;
        int totalGardens = n;
        int totalAssigned = 0;
        vector<int> result(n + 1, -1);

        AssignFlowers(adj, result, totalFlowers, totalGardens, totalAssigned,
                      1);
        result.erase(result.begin());
        return result;
    }
};