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
public:
    void dfs(TreeNode* root, string temp, string& result) {
        if (root == nullptr) {
            return;
        }

        temp += root->val + 'a';
        if (root->left == nullptr && root->right == nullptr) {
            reverse(temp.begin(), temp.end());
            if (temp < result) {
                result = temp;
                return;
            }
           
        }

        dfs(root->left, temp, result);
        dfs(root->right, temp, result);

        return;
    }
    string smallestFromLeaf(TreeNode* root) {
        string temp = "";
        string result = "zzzzzzzzzzzzzzzzzzzzzzzzzzzzzz";
        dfs(root, temp, result);

        return result;
    }
};