/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */

class Solution {
    TreeNode* targetRoot = nullptr;

    TreeNode* reffnode = nullptr;

public:
    void findRoot(TreeNode* root, TreeNode* target) {
        if (root == nullptr) {
            return;
        }
        

        if (root->left == target || root->right == target) {
            targetRoot = root;
            return;
        }

        findRoot(root->left, target);
        findRoot(root->right, target);
    }

    void dfs(TreeNode* root, TreeNode* target) {
        if (root == nullptr)
            return;

        if (root->val == targetRoot->val) {
            if (root->left && root->left->val == target->val) {
                reffnode = root->left;
            } else if (root->right && root->right->val == target->val) {
                reffnode = root->right;
            }
            return;
        }

        dfs(root->left, target);
        dfs(root->right, target);

        return;
    }
    TreeNode* getTargetCopy(TreeNode* original, TreeNode* cloned,
                            TreeNode* target) {
        if(original->val == target->val){
            if(cloned->val == target->val){
                return cloned;
            }
        }

        // find root in og tree of target
        findRoot(original, target);
        if (original == nullptr)
            return nullptr;
        if (targetRoot == nullptr)
            return nullptr;

        // find the reference in clone.
        dfs(cloned, target);

        return reffnode;
    }
};