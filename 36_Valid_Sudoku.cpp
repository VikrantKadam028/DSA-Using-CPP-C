class Solution {
public:
    bool isValidSudoku(vector<vector<char>>& board) {
        int row = board.size();
        int col = board[0].size();

        // evaluate rows.
        for (int i = 0; i < row; i++) {
            unordered_map<char, int> mpp_row;
            for (int j = 0; j < col; j++) {
                if (board[i][j] == '.')
                    continue;

                mpp_row[board[i][j]]++;

                if (mpp_row[board[i][j]] > 1)
                    return false;
            }
        }

        // evalaute col
        for (int j = 0; j < col; j++) {

            unordered_map<char, int> mpp;

            for (int i = 0; i < row; i++) {

                if (board[i][j] == '.')
                    continue;

                mpp[board[i][j]]++;

                if (mpp[board[i][j]] > 1) {
                    return false;
                }
            }
        }

        // evaluate 3x3 matrix
        for (int i = 0; i < row; i += 3) {
            for (int j = 0; j < col; j += 3) {

                unordered_map<char, int> mpp;

                for (int r = i; r < i + 3; r++) {
                    for (int c = j; c < j + 3; c++) {
                        if (board[r][c] == '.')
                            continue;

                        mpp[board[r][c]]++;

                        if (mpp[board[r][c]] > 1)
                            return false;
                    }
                }
            }
        }
        return true;
    }
};