class Solution {
private:
    set<int> st;
    vector<vector<int>> adj;

public:
    bool dfs(vector<vector<char>>& board, string word, int idx, int id,
             int col) {
        if (idx == word.size() - 1) {
            return true;
        }

        for (int n : adj[id]) {
            int r = n / col;
            int c = n % col;

            char ch = board[r][c];

            if (ch == word[idx + 1] && st.find(n) == st.end()) {

                st.insert(n);
                if (dfs(board, word, idx + 1, n, col)) {
                    return true;
                }
                st.erase(n);
            }
        }

        st.erase(id);
        return false;
    }

    bool exist(vector<vector<char>>& board, string word) {
        // generate ID's
        int row = board.size();
        int col = board[0].size();

        //character-pruning
        int boardFreq[128] = {0};
        int wordFreq[128] = {0};

        for(int i=0;i<row;i++){
            for(int j=0;j<col;j++){
                boardFreq[board[i][j]]++;
            }
        }

        for (char c : word) {
            wordFreq[c]++;
        }

        for (int i = 0; i < 128; i++) {
            if (wordFreq[i] > boardFreq[i]) {
                return false;
            }
        }

        adj.clear();
        adj.resize(row * col);

        // add neigh
        for (int i = 0; i < row; i++) {
            for (int j = 0; j < col; j++) {

                int id = i * col + j;
                int nr = i;
                int nc = j;

                // check 4 neigh
                // left
                if (nc > 0) {
                    int newId = nr * col + (nc - 1);
                    adj[id].push_back(newId);
                }

                // right
                if (nc < col - 1) {
                    int newId = nr * col + (nc + 1);
                    adj[id].push_back(newId);
                }

                // top
                if (nr > 0) {
                    int newId = (nr - 1) * col + nc;
                    adj[id].push_back(newId);
                }

                // bottom
                if (nr < row - 1) {
                    int newId = (nr + 1) * col + nc;
                    adj[id].push_back(newId);
                }
            }
        }

        for (int i = 0; i < row; i++) {
            for (int j = 0; j < col; j++) {

                if (board[i][j] == word[0]) {

                    int id = i * col + j;

                    st.clear();
                    st.insert(id);

                    if (dfs(board, word, 0, id, col)) {
                        return true;
                    }
                }
            }
        }

        return false;
    }
};

/*
class Solution {
    vector<vector<int>> nextPos;
    set<pair<int, int>> visited_Cells;

public:
    bool visited(int nr, int nc) {
        return visited_Cells.find({nr, nc}) != visited_Cells.end();
    }
    int heuristic(vector<vector<char>>& board, string word, int currRow,
                  int currCol, char nextChar) {
        if (!isalpha(nextChar))
            return 0;

        nextPos.clear();

        int row = board.size();
        int col = board[0].size();

        // SINGLE ROW
        if (row == 1) {

            if (currCol > 0 && board[currRow][currCol - 1] == nextChar) {
                nextPos.push_back({currRow, currCol - 1});
            }

            if (currCol < col - 1 && board[currRow][currCol + 1] == nextChar) {
                nextPos.push_back({currRow, currCol + 1});
            }

            return nextPos.size();
        }

        // SINGLE COLUMN
        if (col == 1) {

            if (currRow > 0 && board[currRow - 1][currCol] == nextChar) {
                nextPos.push_back({currRow - 1, currCol});
            }

            if (currRow < row - 1 && board[currRow + 1][currCol] == nextChar) {
                nextPos.push_back({currRow + 1, currCol});
            }

            return nextPos.size();
        }

        // IF CORNER
        if (currRow == 0 && currCol == 0) {

            if (board[currRow][currCol + 1] == nextChar) {
                nextPos.push_back({currRow, currCol + 1});
            }

            if (board[currRow + 1][currCol] == nextChar) {
                nextPos.push_back({currRow + 1, currCol});
            }

            return nextPos.size();
        }

        else if (currRow == 0 && currCol == col - 1) {

            if (board[currRow][currCol - 1] == nextChar) {
                nextPos.push_back({currRow, currCol - 1});
            }

            if (board[currRow + 1][currCol] == nextChar) {
                nextPos.push_back({currRow + 1, currCol});
            }

            return nextPos.size();
        }

        else if (currRow == row - 1 && currCol == 0) {

            if (board[currRow][currCol + 1] == nextChar) {
                nextPos.push_back({currRow, currCol + 1});
            }

            if (board[currRow - 1][currCol] == nextChar) {
                nextPos.push_back({currRow - 1, currCol});
            }

            return nextPos.size();
        }

        else if (currRow == row - 1 && currCol == col - 1) {

            if (board[currRow][currCol - 1] == nextChar) {
                nextPos.push_back({currRow, currCol - 1});
            }

            if (board[currRow - 1][currCol] == nextChar) {
                nextPos.push_back({currRow - 1, currCol});
            }

            return nextPos.size();
        }

        // TOP
        if (currCol > 0 && currCol < col - 1 && currRow == 0) {

            int score = 0;

            if (board[currRow][currCol - 1] == nextChar) {
                nextPos.push_back({currRow, currCol - 1});
                score++;
            }

            if (board[currRow][currCol + 1] == nextChar) {
                nextPos.push_back({currRow, currCol + 1});
                score++;
            }

            if (board[currRow + 1][currCol] == nextChar) {
                nextPos.push_back({currRow + 1, currCol});
                score++;
            }

            return score;
        }

        // LEFT
        else if (currRow > 0 && currRow < row - 1 && currCol == 0) {

            int score = 0;

            if (board[currRow - 1][currCol] == nextChar) {
                nextPos.push_back({currRow - 1, currCol});
                score++;
            }

            if (board[currRow + 1][currCol] == nextChar) {
                nextPos.push_back({currRow + 1, currCol});
                score++;
            }

            if (board[currRow][currCol + 1] == nextChar) {
                nextPos.push_back({currRow, currCol + 1});
                score++;
            }

            return score;
        }

        // RIGHT
        else if (currRow > 0 && currRow < row - 1 && currCol == col - 1) {

            int score = 0;

            if (board[currRow - 1][currCol] == nextChar) {
                nextPos.push_back({currRow - 1, currCol});
                score++;
            }

            if (board[currRow + 1][currCol] == nextChar) {
                nextPos.push_back({currRow + 1, currCol});
                score++;
            }

            if (board[currRow][currCol - 1] == nextChar) {
                nextPos.push_back({currRow, currCol - 1});
                score++;
            }

            return score;
        }

        // BOTTOM
        else if (currCol > 0 && currCol < col - 1 && currRow == row - 1) {

            int score = 0;

            if (board[currRow][currCol - 1] == nextChar) {
                nextPos.push_back({currRow, currCol - 1});
                score++;
            }

            if (board[currRow][currCol + 1] == nextChar) {
                nextPos.push_back({currRow, currCol + 1});
                score++;
            }

            if (board[currRow - 1][currCol] == nextChar) {
                nextPos.push_back({currRow - 1, currCol});
                score++;
            }

            return score;
        }

        // MIDDLE
        else if (currRow > 0 && currRow < row - 1 && currCol > 0 &&
                 currCol < col - 1) {

            int score = 0;

            if (board[currRow - 1][currCol] == nextChar) {
                nextPos.push_back({currRow - 1, currCol});
                score++;
            }

            if (board[currRow + 1][currCol] == nextChar) {
                nextPos.push_back({currRow + 1, currCol});
                score++;
            }

            if (board[currRow][currCol - 1] == nextChar) {
                nextPos.push_back({currRow, currCol - 1});
                score++;
            }

            if (board[currRow][currCol + 1] == nextChar) {
                nextPos.push_back({currRow, currCol + 1});
                score++;
            }

            return score;
        }

        return 0;
    }
    bool solve(vector<vector<char>>& board, string& result, int idx,
               string word, int row, int col, int nrow, int ncol) {

        if (idx == word.size() - 1) {
            return true;
        }

        int score = heuristic(board, word, row, col, word[idx + 1]);
        if (score == 0)
            return false;

        vector<vector<int>> candidates = nextPos;

        for (auto& it : candidates) {
            int nr = it[0];
            int nc = it[1];

            if (visited(nr, nc)) {
                continue;
            }

            if (!visited(nr, nc)) {

                result.push_back(board[nr][nc]);
                visited_Cells.insert({nr, nc});

                if (solve(board, result, idx + 1, word, nr, nc, nrow, ncol)) {
                    return true;
                }

                result.pop_back();
                visited_Cells.erase({nr, nc});
            }
        }
        return false;
    }

    bool exist(vector<vector<char>>& board, string word) {

        if (word.empty())
            return false;

        // CHARACTER FREQUENCY PRUNING
        int boardFreq[128] = {0};
        int wordFreq[128] = {0};

        for (auto& r : board) {
            for (char c : r) {
                boardFreq[c]++;
            }
        }

        for (char c : word) {
            wordFreq[c]++;
        }

        for (int i = 0; i < 128; i++) {
            if (wordFreq[i] > boardFreq[i]) {
                return false;
            }
        }

        visited_Cells.clear();

        for (int i = 0; i < board.size(); i++) {
            for (int j = 0; j < board[0].size(); j++) {

                if (board[i][j] == word[0]) {

                    string result = "";
                    result.push_back(word[0]);

                    visited_Cells.insert({i, j});

                    if (solve(board, result, 0, word, i, j, board.size(),
                              board[0].size())) {
                        return true;
                    }

                    visited_Cells.erase({i, j});
                }
            }
        }

        return false;
    }
};

*/