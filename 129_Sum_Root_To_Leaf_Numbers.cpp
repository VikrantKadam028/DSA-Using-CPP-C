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
    int sum = 0;

public:
    void dfs(TreeNode* root, string& result) {
        if(root == nullptr) return;
        result += to_string(root->val);
        if (root->left == nullptr && root->right == nullptr) {
            sum += stoi(result);
            result.pop_back();
            return;
        }
        dfs(root->left, result);
        dfs(root->right, result);

        result.pop_back();
        return;
    }

    int sumNumbers(TreeNode* root) {
        if (root == nullptr)
            return 0;
        string result = "";

        dfs(root, result);

        return sum;
    }
};