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
    bool nullSeen = false;

public:
    bool bfs(TreeNode* root) {
        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            TreeNode* node = q.front();
            q.pop();

            if (node == nullptr) {
                nullSeen = true;
                continue;
            }
            else if (node != nullptr && nullSeen == true) {
                return false;
            }

            q.push(node->left);
            q.push(node->right);
        }
        return true;
    }
    bool isCompleteTree(TreeNode* root) {
        if (root == nullptr)
            return true;

        if (bfs(root)) {
            return true;
        }
        return false;
    }
};