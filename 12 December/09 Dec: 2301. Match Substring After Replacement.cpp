class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        unordered_map<char, unordered_set<char>> allowed;

        for (const auto& mapping : mappings) {
            allowed[mapping[0]].insert(mapping[1]);
        }

        int n = s.size();
        int m = sub.size();

        for (int start = 0; start <= n - m; start++) {
            bool valid = true;

            for (int j = 0; j < m; j++) {
                char c = sub[j];
                char actual = s[start + j];

                if (actual != c && !allowed[c].count(actual)) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                return true;
            }
        }

        return false;
    }
};
