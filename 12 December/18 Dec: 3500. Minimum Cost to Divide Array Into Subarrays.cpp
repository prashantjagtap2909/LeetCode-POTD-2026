class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        long long total = accumulate(cost.begin(), cost.end(), 0LL);
        long long a = 0, b = 0, dp = 0;

        deque<pair<long long, long long>> q;
        q.push_back({0, 0});

        auto f = [](auto line, long long x) {
            return line.first * x + line.second;
        };

        for (int i = 0; i < nums.size(); i++) {
            a += nums[i];
            b += cost[i];

            while (q.size() > 1 && f(q[0], a) >= f(q[1], a))
                q.pop_front();

            dp = a * b + f(q[0], a);

            long long m = -b;
            long long c = dp + k * (total - b);

            while (q.size() > 1) {
                auto [m1, c1] = q[q.size() - 2];
                auto [m2, c2] = q.back();

                if ((__int128)(c2 - c1) * (m2 - m) <
                    (__int128)(c - c2) * (m1 - m2))
                    break;

                q.pop_back();
            }

            q.push_back({m, c});
        }

        return dp + k * total;
    }
};
