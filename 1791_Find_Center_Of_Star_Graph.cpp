class Solution {
public:
    int countNodes(vector<vector<int>>& edges) {
        set<int> st;

        for (int i = 0; i < edges.size(); i++) {
            st.insert(edges[i][0]);
            st.insert(edges[i][1]);
        }

        return st.size();
    }

    int findCenter(vector<vector<int>>& edges) {
        int n = countNodes(edges);

        vector<vector<int>> adj(n + 1);

        for (int i = 0; i < edges.size(); i++) {
            int u = edges[i][0];
            int v = edges[i][1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        for (int i = 1; i < adj.size(); i++) {
            int len = adj[i].size();

            if (len == n - 1) {
                return i;
            }
        }

        return -1;
    }
};