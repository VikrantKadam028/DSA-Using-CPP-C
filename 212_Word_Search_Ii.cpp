
class Solution {
    vector<vector<int>> adj;
    vector<bool> visited;

public:
    bool dfs(vector<vector<char>>& board, int id, int idx, int col,
             string& word) {
        if (idx == word.size() - 1) {
            return true;
        }

        for (int n : adj[id]) {
            int r = n / col;
            int c = n % col;

            char ch = board[r][c];

            if (ch == word[idx + 1] && !visited[n]) {

                visited[n] = true;

                if (dfs(board, n, idx + 1, col, word)) {
                    return true;
                }

                visited[n] = false;
            }
        }
        return false;
    }

    vector<string> findWords(vector<vector<char>>& board,
                             vector<string>& words) {
        vector<string> result;
        int row = board.size();
        int col = board[0].size();
        unordered_set<string> res;

        adj.resize(row * col);

        for (int i = 0; i < row; i++) {
            for (int j = 0; j < col; j++) {
                int id = i * col + j;

                int nr = i;
                int nc = j;

                int newId = 0;

                // check neigh
                if (nc > 0) {
                    newId = i * col + (nc - 1);
                    adj[id].push_back(newId);
                }

                if (nc < col - 1) {
                    newId = i * col + (nc + 1);
                    adj[id].push_back(newId);
                }

                if (nr > 0) {
                    newId = (nr - 1) * col + j;
                    adj[id].push_back(newId);
                }

                if (nr < row - 1) {
                    newId = (nr + 1) * col + j;
                    adj[id].push_back(newId);
                }
            }
        }

        // character pruning
        vector<int> freq(26, 0);

        for (auto& r : board) {
            for (char ch : r) {
                freq[ch - 'a']++;
            }
        }

        visited.resize(row * col, false);

        int idx = words.size();
        string start = "";

        while (idx--) {
            start = words[idx];

            // Character frequency pruning
            vector<int> required(26, 0);
            bool possible = true;

            for (char ch : start) {
                required[ch - 'a']++;

                if (required[ch - 'a'] > freq[ch - 'a']) {
                    possible = false;
                    break;
                }
            }

            if (!possible)
                continue;

            // Reverse word optimization
            if (freq[start[0] - 'a'] > freq[start.back() - 'a']) {
                reverse(start.begin(), start.end());
            }

            fill(visited.begin(), visited.end(), false);

            for (int i = 0; i < row; i++) {
                for (int j = 0; j < col; j++) {

                    if (board[i][j] == start[0]) {
                        int currIdx = 0;
                        int id = i * col + j;

                        visited[id] = true;

                        if (dfs(board, id, currIdx, col, start)) {
                            res.insert(words[idx]);
                        }

                        visited[id] = false;
                    }
                }
            }
        }

        for (auto& it : res) {
            result.push_back(it);
        }

        return result;
    }
};
