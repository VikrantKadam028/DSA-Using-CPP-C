class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        vector<vector<int>> result;

        int row = land.size();
        int col = land[0].size();
        set<pair<int, int>> st;

        for (int i = 0; i < row; i++) {
            for (int j = 0; j < col; j++) {
                if (land[i][j] == 1 && st.find({i, j}) == st.end()) {
                    vector<int> res;
                    res.push_back(i);
                    res.push_back(j);

                    // get the rightmost boundary
                    int nextCol = j + 1;
                    int Rrow = i;
                    int Rcol = j;
                    while (nextCol < col && land[i][nextCol] == 1) {
                        if (st.find({i, nextCol}) == st.end()) {
                            st.insert({i, nextCol});

                            Rrow = i;
                            Rcol = nextCol;
                            nextCol++;
                        } else {
                            break;
                        }
                    }

                    // get down to find end boundary
                    int Brow = Rrow;
                    int Bcol = Rcol;

                    for (int b = Rrow + 1; b < row; b++) {
                        if (land[b][Rcol] == 1 &&
                            st.find({b, Rcol}) == st.end()) {
                            st.insert({b, Rcol});

                            Brow = b;
                            Bcol = Rcol;
                        } else {
                            break;
                        }
                    }

                    res.push_back(Brow);
                    res.push_back(Bcol);
                    result.push_back(res);

                    // mark all visited
                    for (int ni = i; ni <= Brow; ni++) {
                        for (int nj = j; nj <= Bcol; nj++) {
                            if (st.find({ni, nj}) == st.end() &&
                                land[ni][nj] == 1) {
                                st.insert({ni, nj});
                            }
                        }
                    }
                }
            }
        }

        return result;
    }
};