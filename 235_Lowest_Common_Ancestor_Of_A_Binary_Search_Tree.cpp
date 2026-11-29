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
public:
    TreeNode* ans = nullptr;
    void func(TreeNode* root, TreeNode* p, TreeNode* q) {
        if (root == nullptr)
            return;

        if (root == p || root == q) {
            ans = root;
            return;
        }

        if (p->val < root->val && q->val < root->val) {
            func(root->left, p, q);
        }

        else if (p->val > root->val && q->val > root->val) {
            func(root->right, p, q);
        }

        else if (p->val < root->val && q->val > root->val) {
            ans = root;
        }
        return;
    }

    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        if (root == nullptr)
            return nullptr;

        if(p->val < q->val){
            func(root, p, q);
        }else {
            func(root, q,p);
        }
        return ans;
    }
};