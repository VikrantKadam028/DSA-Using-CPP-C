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

// - O(n) and its is kind of similar to sum of subarraya equalto k.
class Solution {
    unordered_map<long long, int> mpp;
    int cnt = 0;

public:
    void func(TreeNode* root, int targetSum, long long sum) {
        if (root == nullptr)
            return;

        sum += root->val;

        long long rem = sum - targetSum;
        if (mpp.find(rem) != mpp.end()) {
            cnt += mpp[rem];
        }
        mpp[sum] += 1;

        func(root->left, targetSum, sum);
        func(root->right, targetSum, sum);

        mpp[sum]-=1;
        return;
    }
    int pathSum(TreeNode* root, int targetSum) {
        if (root == nullptr)
            return 0;
        mpp[0] = 1;

        long long sum = 0;
        func(root, targetSum, sum);

        return cnt;
    }
};

/*
- (n^2)

class Solution {
    int cnt = 0;

public:
    void preorder(TreeNode* root, vector<TreeNode*>& nodes) {
        if (root == nullptr)
            return;

        nodes.push_back(root);
        preorder(root->left, nodes);
        preorder(root->right, nodes);

        return;
    }
    void func(TreeNode* root, int targetSum, long long sum) {
        if (root == nullptr)
            return;

        sum += root->val;

        if (sum == targetSum) {
            cnt++;
        }

        func(root->left, targetSum, sum);
        func(root->right, targetSum, sum);

        return;
    }
    int pathSum(TreeNode* root, int targetSum) {

        vector<TreeNode*> nodes;
        preorder(root, nodes);

        for (int i = 0; i < nodes.size(); i++) {
            long long sum = 0;
            TreeNode* newRoot = nodes[i];

            func(newRoot, targetSum, sum);
        }

        return cnt;
    }
};
*/