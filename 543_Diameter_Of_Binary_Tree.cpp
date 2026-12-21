class Solution {
    int sum = 0;
    int res = 0;

public:
    int height(TreeNode* root) {
        if (root == nullptr)
            return 0;

        int leftH = height(root->left);
        int rightH = height(root->right);
        sum = leftH + rightH;
        res = max(res, sum);

        return 1 + max(leftH, rightH);
    }

    int diameterOfBinaryTree(TreeNode* root) {
        if (root == nullptr)
            return 0;

        height(root);

        return res;
    }
};