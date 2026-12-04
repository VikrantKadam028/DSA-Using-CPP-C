class Solution {
public:
    int kthSmallest(vector<vector<int>>& matrix, int k) {
        vector<int> nums;

        int row = matrix.size();
        int col = matrix[0].size();

        for (int i = 0; i < row; i++) {
            for (int j = 0; j < col; j++) {
                nums.push_back(matrix[i][j]);
            }
        }

        sort(nums.begin(), nums.end());

        return nums[k - 1];
    }
};