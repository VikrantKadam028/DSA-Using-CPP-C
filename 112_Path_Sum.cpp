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

    int cnt = 0;

public:
    void func(TreeNode* root, int targetSum, int sum) {
        if (root == nullptr)
            return;
        sum += root->val;

        if (root->left == nullptr && root->right == nullptr) {
            if (sum == targetSum) {
                cnt++;
            }
            return;
        }

        func(root->left, targetSum, sum);

        func(root->right, targetSum, sum);

        return;
    }
    bool hasPathSum(TreeNode* root, int targetSum) {
        int sum = 0;

        func(root, targetSum, sum);

        return cnt > 0 ? true : false;
    }
};