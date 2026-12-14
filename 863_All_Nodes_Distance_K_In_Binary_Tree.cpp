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
    TreeNode* root2 = nullptr;
    TreeNode* ancestor = nullptr;

public:
    void placeRoot(TreeNode* root, TreeNode* target) {
        if (root == nullptr)
            return;

        if (root == target) {
            root2 = root;
            return;
        }
        if (root->left == target) {
            ancestor = root;
            root2 = root->left;
            return;
        }

        if (root->right == target) {
            ancestor = root;
            root2 = root->right;
            return;
        }

        placeRoot(root->left, target);
        placeRoot(root->right, target);
    }

    void dfs(TreeNode* node, TreeNode* prev, int k, vector<int>& ans) {

        if (node == nullptr)
            return;

        if (k == 0) {
            ans.push_back(node->val);
            return;
        }

        if (node->left != prev)
            dfs(node->left, node, k - 1, ans);

        if (node->right != prev)
            dfs(node->right, node, k - 1, ans);
    }

    void buildParent(TreeNode* root, map<TreeNode*, TreeNode*>& mpp) {
        if (root == nullptr) {
            return;
        }

        if (root->left != nullptr) {
            mpp[root->left] = root;
            buildParent(root->left, mpp);
        }

        if (root->right != nullptr) {
            mpp[root->right] = root;
            buildParent(root->right, mpp);
        }
    }

    void backWard(TreeNode* ancestor, map<TreeNode*, TreeNode*>& mpp, int k,
                  vector<int>& ans, TreeNode* target) {
        int no = k;
        while (true) {
            if (k < 0)
                break;
            TreeNode* Upper = mpp[ancestor];
            dfs(Upper, ancestor, k, ans);
            ancestor = Upper;
            k--;
        }
    }

    vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {

        vector<int> ans;
        if (k == 0) {
            ans.push_back(target->val);
            return ans;
        }
        map<TreeNode*, TreeNode*> parents;
        buildParent(root, parents);

        placeRoot(root, target);

        // check left, right
        dfs(root2, target, k, ans);

        // check ansector
        dfs(ancestor, target, k - 1, ans);

        // check grand-ancestor
        if (ancestor != root) {
            if (k > 1) {
                backWard(ancestor, parents, k - 2, ans, target);
            }
        }

        return ans;
    }
};