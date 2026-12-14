/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left),
 * right(right) {}
 * };
 */
class Solution {
    unordered_map<int, vector<int>> adj;
    int cnt = 0;

public:
    void buildGraph(TreeNode* root) {
        if (root == nullptr)
            return;

        if (root->left != nullptr) {
            adj[root->val].push_back(root->left->val);
            adj[root->left->val].push_back(root->val);

            buildGraph(root->left);
        }

        if (root->right != nullptr) {
            adj[root->val].push_back(root->right->val);
            adj[root->right->val].push_back(root->val);

            buildGraph(root->right);
        }
    }
    void bfs(int start, set<int>& st) {
        queue<int> q;
        q.push(start);

        st.insert(start);

        while (!q.empty()) {
            int size = q.size();
            bool isNeigh = false;

            for (int i = 0; i < size; i++) {
                int node = q.front();
                q.pop();

                for (int neigh : adj[node]) {
                    if (st.find(neigh) == st.end()) {
                        q.push(neigh);
                        st.insert(neigh);
                        isNeigh = true;
                    }
                }
            }

            if (isNeigh)
                cnt++;
        }
    }
    int amountOfTime(TreeNode* root, int start) {
        set<int> st;
        buildGraph(root);
        bfs(start, st);

        return cnt;
    }
};