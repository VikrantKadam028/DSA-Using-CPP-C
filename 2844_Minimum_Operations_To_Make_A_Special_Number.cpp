class Solution {
public:
    int minimumOperations(string nums) {
        int n = nums.length();
        unordered_map<int, vector<vector<int>>> mpp;

        // check for 00 / 0.
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (nums[i] == '0' && nums[j] == '0') {
                    vector<int> temp = {i, j};
                    mpp[00].push_back(temp);
                }
            }
        }

        // traverse for 25
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (nums[i] == '2' && nums[j] == '5') {
                    vector<int> temp = {i, j};
                    mpp[25].push_back(temp);
                }
            }
        }

        // tarverse for 50
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (nums[i] == '5' && nums[j] == '0') {
                    vector<int> temp = {i, j};
                    mpp[50].push_back(temp);
                }
            }
        }

        // traverse for 75
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (nums[i] == '7' && nums[j] == '5') {
                    vector<int> temp = {i, j};
                    mpp[75].push_back(temp);
                }
            }
        }

        bool nofound = true;
        // if dont find any of above.
        for (auto& it : mpp) {
            if (it.second.size() > 0) {
                nofound = false;
                break;
            }
        }

        int mini = INT_MAX;

        bool tocalc = true;
        if (nofound) {
            tocalc = false;

            // search for single 0.
            for (char c : nums) {
                if (c == '0' && nums.length() > 1) {
                    mini = min(mini, n - 1);
                    return mini;
                } else if (c == '0' && nums.length() == 1) {
                    return 0;
                }
            }

            // remove all
            return nums.length();
        }

        if (tocalc) {
            for (auto& it : mpp) {
                vector<vector<int>> temp = it.second;

                for (int i = 0; i < temp.size(); i++) {
                    int start = temp[i][0];
                    int end = temp[i][1];

                    int total = 0;

                    // middle distance
                    total += (end - start - 1);

                    // end distance
                    total += (n - end - 1);

                    mini = min(mini, total);
                }
            }
        }

        // if (nums.find('0') != string::npos) {
        //     mini = min(mini, n - 1);
        // }

        return mini;
    }
};