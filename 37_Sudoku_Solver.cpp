class Solution {
    vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8, 9};

public:
    int heuristic(vector<vector<char>>& board, int n, int row , int col) {
        int score = 0;

        char no = board[row][col];

        // Check row
        for (int r = 0; r < n; r++) {
            if (r != col && board[row][r] == no) {
                score++;
            }
        }

        // Check column
        for (int c = 0; c < n; c++) {
            if (c != row && board[c][col] == no) {
                score++;
            }
        }

        // Check 3x3 box
        int startRow = (row / 3) * 3;
        int startCol = (col / 3) * 3;

        for (int r = startRow; r < startRow + 3; r++) {
            for (int c = startCol; c < startCol + 3; c++) {

                if ((r != row || c != col) && board[r][c] == no) {
                    score++;
                }
            }
        }

         return score > 0 ? 1 : 0;
    }
    bool solve(vector<vector<char>>& board, int idx,
               vector<vector<char>>& result, int n, int currCol, int currRow,
               int overallCnt) {

        if (currRow == n)
            return true;

        if (currCol == n) {
            return solve(board, 0, result, n, 0, currRow + 1, overallCnt);
        }

        if (board[currRow][currCol] != '.') {
            return solve(board, 0, result, n, currCol + 1, currRow, overallCnt);
        }

        if (idx == nums.size())
            return false;

        // Don't take current number
        if (solve(board, idx + 1, result, n, currCol, currRow, overallCnt))
            return true;

        // Try current number
        char val = board[currRow][currCol];
        board[currRow][currCol] = nums[idx] + '0';
        if (heuristic(board, n, currRow, currCol) == 0) {
            if (solve(board, 0, result, n, currCol + 1, currRow,
                      overallCnt + 1))
                return true;
        }

        board[currRow][currCol] = val;

        return false;
    }

    void solveSudoku(vector<vector<char>>& board) {
        vector<vector<char>> result;
        solve(board, 0, result, board.size(), 0, 0, 0);
    }
};