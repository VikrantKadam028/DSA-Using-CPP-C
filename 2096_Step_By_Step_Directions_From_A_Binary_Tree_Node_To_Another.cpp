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
    TreeNode* ans = nullptr;

public:
    int findLCA(TreeNode* root, int p, int q, int rootVal) {
        if (root == nullptr) {
            return 0;
        }

        int left = findLCA(root->left, p, q, rootVal);
        int right = findLCA(root->right, p, q, rootVal);

        int self = 0;
        if (root->val == p || root->val == q) {

            self = 1;
        }
        int total = self + right + left;

        if (ans == nullptr && total == 2) {
            ans = root;
        }
        return total;
    }

    bool buildLeft(TreeNode* root, string& result, int startVal) {
        if (!root)
            return false;

        result += 'U';

        if (root->val == startVal)
            return true;

        if (buildLeft(root->left, result, startVal))
            return true;

        if (buildLeft(root->right, result, startVal))
            return true;

        result.pop_back();
        return false;
    }

    bool buildRight(TreeNode* root, string& result, int destVal) {
        if (root == nullptr)
            return false;

        if (root->val == destVal)
            return true;

        result += 'L';

        if (buildRight(root->left, result, destVal))
            return true;

        result.pop_back();

        result += 'R';

        if (buildRight(root->right, result, destVal))
            return true;

        result.pop_back();

        return false;
    }

    bool findStartSide(TreeNode* root, int startValue) {
        if (root == nullptr) {
            return false;
        }

        if (root->val == startValue) {
            return true;
        }

        return findStartSide(root->left, startValue) ||
               findStartSide(root->right, startValue);
    }

    string getDirections(TreeNode* root, int startValue, int destValue) {
        ans = nullptr;

        if (root == nullptr)
            return "";

        if (root->val == startValue) {
            if (root->left && root->left->val == destValue) {
                return "L";
            } else if (root->right && root->right->val == destValue) {
                return "R";
            }
        }

        // Get the LCA.
        findLCA(root, startValue, destValue, root->val);

        // build path
        TreeNode* newRoot = ans;
        string result = "";

        // CASES
        // LCA itself is the startVal.
        if (newRoot->val == startValue) {
            buildRight(newRoot, result, destValue);
            return result;
        }

        // LCA is the destVal.
        if (newRoot->val == destValue) {
            bool isLeft = findStartSide(newRoot->left, startValue);

            if (isLeft)
                buildLeft(newRoot->left, result, startValue);
            else
                buildLeft(newRoot->right, result, startValue);

            return result;
        }

        bool isLeft = findStartSide(newRoot->left, startValue);

        // first build path for start node & dest node;
        if (isLeft) {
            buildLeft(newRoot->left, result, startValue);
            result += 'R';
            string temp = "";
            buildRight(newRoot->right, temp, destValue);
            result += temp;
        } else {
            buildLeft(newRoot->right, result, startValue);

            result += 'L';
            string temp = "";
            buildRight(newRoot->left, temp, destValue);
            result += temp;
        }
        return result;
    }
};