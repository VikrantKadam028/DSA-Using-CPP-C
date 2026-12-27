
class Solution {
    bool isPossible = false;

public:
    void bfs(vector<vector<int>>& grid, int health,
             priority_queue<pair<int, pair<int, int>>>& pq,
             pair<int, int>& targets, int currRow, int currCol) {

        int dr[] = {-1, 1, 0, 0};
        int dc[] = {0, 0, -1, 1};

        vector<vector<int>> maxHealth(grid.size(),
                                      vector<int>(grid[0].size(), -1));

        if (grid[currRow][currCol] == 1) {
            health--;
        }

        if (health <= 0) {
            isPossible = false;
            return;
        }

        maxHealth[currRow][currCol] = health;

        pq.push({health, {currRow, currCol}});

        while (!pq.empty()) {
            int h = pq.top().first;
            int row = pq.top().second.first;
            int col = pq.top().second.second;

            pq.pop();

            if (h < maxHealth[row][col]) {
                continue;
            }

            if (row == targets.first && col == targets.second) {
                isPossible = true;
                return;
            }

            for (int i = 0; i < 4; i++) {
                int nr = row + dr[i];
                int nc = col + dc[i];

                if (nr < 0 || nc < 0 || nr >= grid.size() ||
                    nc >= grid[0].size()) {
                    continue;
                }

                int newH = h - grid[nr][nc];

                if (newH <= 0) {
                    continue;
                }

                if (newH > maxHealth[nr][nc]) {

                    maxHealth[nr][nc] = newH;

                    pq.push({newH, {nr, nc}});
                }
            }
        }
    }

    bool findSafeWalk(vector<vector<int>>& grid, int health) {

        priority_queue<pair<int, pair<int, int>>> pq;

        int row = grid.size();
        int col = grid[0].size();

        pair<int, int> targets = {row - 1, col - 1};

        bfs(grid, health, pq, targets, 0, 0);

        return isPossible ? true : false;
    }
};
