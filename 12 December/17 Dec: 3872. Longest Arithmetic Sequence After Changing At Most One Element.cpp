class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        vector<pair<int, int>> prefix(nums.size(), {1, 0}),
                                suffix(nums.size(), {1, 0});
        int prevDiff = 0;

        for (int i = 1; i < nums.size(); i++) {
            if (nums[i] - nums[i-1] == prevDiff)
                prefix[i] = {prefix[i-1].first+1, prevDiff};
            else {
                prevDiff = nums[i] - nums[i-1];
                prefix[i] = {2, prevDiff};
            }
        }

        prevDiff = 0;

        for (int i = nums.size()-2; i >= 0; i--) {
            if (nums[i+1] - nums[i] == prevDiff)
                suffix[i] = {suffix[i+1].first+1, prevDiff};
            else {
                prevDiff = nums[i+1] - nums[i];
                suffix[i] = {2, prevDiff};
            }
        }

        int ans = max({
            prefix[nums.size() - 1].first,
            suffix[0].first,
            suffix[1].first + 1,
            prefix[nums.size() - 2].first + 1
        });

        for (int i = 1; i < nums.size() - 1; i++) {
            ans = max({
                ans,
                prefix[i - 1].first + 1,
                suffix[i + 1].first + 1
            });

            long long diff = (long long)nums[i + 1] - nums[i - 1];

            if (diff % 2 == 0) {
                long long d = diff / 2;

                int left = (i >= 2 && prefix[i - 1].second == d)
                    ? prefix[i - 1].first : 1;

                int right = (i <= nums.size() - 3 && suffix[i + 1].second == d)
                    ? suffix[i + 1].first : 1;

                ans = max(ans, left + 1 + right);
            }
        }

        return ans;
    }
};
