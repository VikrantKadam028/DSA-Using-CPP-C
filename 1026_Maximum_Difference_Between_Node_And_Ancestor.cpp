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

    int diff = -1;

public:
    void dfs(TreeNode* root, int mini, int maxi) {

        if (root == nullptr) {
            return;
        }

        mini = min(mini, root->val);
        maxi = max(maxi, root->val);

        if (root->left == nullptr && root->right == nullptr) {
            diff = max(diff, maxi - mini);
            return;
        }

        dfs(root->left, mini, maxi);
        dfs(root->right, mini, maxi);

        return;
    }
    int maxAncestorDiff(TreeNode* root) {
        if (root == nullptr)
            return 0;
        int mini = INT_MAX;
        int maxi = INT_MIN;
        dfs(root, mini, maxi);

        return diff;
    }
};