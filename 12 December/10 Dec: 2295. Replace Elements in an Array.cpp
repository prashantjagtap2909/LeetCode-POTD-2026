class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> mp;

        for (int i = operations.size() - 1; i >= 0; i--) {
            int x = operations[i][0];
            int y = operations[i][1];

            mp[x] = mp.count(y) ? mp[y] : y;
        }

        for (int& x : nums) {
            if (mp.count(x)) {
                x = mp[x];
            }
        }

        return nums;
    }
};
