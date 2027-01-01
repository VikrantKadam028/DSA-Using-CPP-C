class Solution {
public:
    int heuristic(vector<vector<int>>& grid, set<pair<int, int>>& st, int row,
                  int col, int currRow, int currCol) {
        int cnt = 0;
        int dr[] = {-1, 0, 0, 1};
        int dc[] = {0, -1, 1, 0};

        for (int i = 0; i < 4; i++) {
            int nr = dr[i] + currRow;
            int nc = dc[i] + currCol;

            if (nr >= 0 && nr < row && nc >= 0 && nc < col) {
                if (grid[nr][nc] == 1 && st.find({nr, nc}) == st.end()) {
                    cnt++;
                }
            }
        }
        return cnt;
    }
    void solve(vector<vector<int>>& grid, int& maxi, set<pair<int, int>>& st,
               int row, int col, int currRow, int currCol, int& cnt) {
        int dr[] = {-1, 0, 0, 1};
        int dc[] = {0, -1, 1, 0};

        maxi = max(maxi, cnt);
        if (heuristic(grid, st, row, col, currRow, currCol) == 0) {
            return;
        }

        for (int i = 0; i < 4; i++) {
            int nr = dr[i] + currRow;
            int nc = dc[i] + currCol;

            if (nr >= 0 && nr < row && nc >= 0 && nc < col) {
                if (grid[nr][nc] == 1 && st.find({nr, nc}) == st.end()) {
                    st.insert({nr, nc});
                    cnt++;
                    solve(grid, maxi, st, row, col, nr, nc, cnt);
                }
            }
        }

        return;
    }
    int maxAreaOfIsland(vector<vector<int>>& grid) {
        int maxi = INT_MIN;

        set<pair<int, int>> st;
        int row = grid.size();
        int col = grid[0].size();

        for (int i = 0; i < row; i++) {
            for (int j = 0; j < col; j++) {
                if (grid[i][j] == 1 && st.find({i, j}) == st.end()) {
                    int cnt = 1;
                    st.insert({i, j});
                    solve(grid, maxi, st, row, col, i, j, cnt);
                }
            }
        }

        return maxi == INT_MIN ? 0 : maxi;
    }
};