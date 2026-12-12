class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int n = nums.size();

        int max1 = INT_MIN;
        int max2 = INT_MIN;

        for(auto &e : nums)
        {
            if(max1 < abs(e))
            {
                max2 = max1;
                max1 = abs(e);
            }
            else if(max2 < abs(e))
                max2 = abs(e);
        }

        long long res = 1e5 * max1 * max2 * 1LL;

        return res;
    }
};
