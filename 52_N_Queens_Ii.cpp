class Solution {
private:
    vector<vector<int>> QueensPos;

public:
    // Heuristic : no of queens gets attacked
    int heuristic(vector<vector<int>>& matrix, int n,
                  vector<vector<int>>& QueensPos) {

        int score = 0;

        int dx[] = {-1, -1, 1, 1};
        int dy[] = {-1, 1, -1, 1};

        for (int i = 0; i < QueensPos.size(); i++) {

            int QRow = QueensPos[i][0];
            int QCol = QueensPos[i][1];

            // Check row
            for (int j = 0; j < n; j++) {
                if (j != QCol && matrix[QRow][j] == 1) {
                    score++;
                }
            }

            // Check column
            for (int j = 0; j < n; j++) {
                if (j != QRow && matrix[j][QCol] == 1) {
                    score++;
                }
            }

            // Check diagonals
            for (int d = 0; d < 4; d++) {

                int nr = QRow + dx[d];
                int nc = QCol + dy[d];

                while (nr >= 0 && nr < n && nc >= 0 && nc < n) {

                    if (matrix[nr][nc] == 1) {
                        score++;
                    }

                    nr += dx[d];
                    nc += dy[d];
                }
            }
        }

        return score / 2;
    }

    void solve(vector<vector<int>>& matrix, vector<vector<string>>& ans,
               int ColPos, int currRow, int n) {

        // when we filled each col with one queen and score is 0, we got the
        // solution.
        if (ColPos == n && heuristic(matrix, n, QueensPos) == 0) {
            vector<string> board;

            for (int i = 0; i < n; i++) {
                string temp(n, '.');

                for (int j = 0; j < n; j++) {
                    if (matrix[i][j] == 1) {
                        temp[j] = 'Q';
                    }
                }

                board.push_back(temp);
            }
            ans.push_back(board);
            return;
        }

        if (currRow == n)
            return;

        // dont take the curr col pos.
        solve(matrix, ans, ColPos, currRow + 1, n);

        // take the col position.
        matrix[currRow][ColPos] = 1;
        QueensPos.push_back({currRow, ColPos});
        if (heuristic(matrix, n, QueensPos) == 0) {
            solve(matrix, ans, ColPos + 1, 0, n);
        }
        QueensPos.pop_back();
        matrix[currRow][ColPos] = 0;

        return;
    }

    int totalNQueens(int n) {
        int row = n;
        int col = n;
        vector<vector<int>> matrix(row, vector<int>(col, 0));

        vector<vector<string>> ans;
        if (n == 1) {
            ans.push_back({"Q"});
            return ans.size();
        }

        solve(matrix, ans, 0, 0, n);

        return ans.size();
    }
};