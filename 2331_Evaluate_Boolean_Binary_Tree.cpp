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
    bool solve(TreeNode* root) {
        if (root == nullptr)
            return false;

        if (root->left == nullptr && root->right == nullptr) {
            if (root->val == 0) {
                return false;
            }
            return true;
        }

        if (root->val == 2) {
            if (root->left && root->right) {
                return (solve(root->left) || solve(root->right));
            }
        }

        if (root->val == 3) {
            if (root->left && root->right) {
                return (solve(root->left) && solve(root->right));
            }
        }

        return false;
    }
    bool evaluateTree(TreeNode* root) {
        bool result;

        result = solve(root);

        return result;
    }
};