class Solution {
private:
    int find(vector<int>& parent, int i) {
        if (parent[i] == i) {
            return i;
        }
        return parent[i] = find(parent, parent[i]);
    }

    void unite(vector<int>& parent, int i, int j) {
        int rootI = find(parent, i);
        int rootJ = find(parent, j);
        if (rootI != rootJ) {
            parent[rootI] = rootJ;
        }
    }

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        vector<int> parent(n);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        vector<bool> result;
        result.reserve(requests.size());

        for (const auto& req : requests) {
            int rootU = find(parent, req[0]);
            int rootV = find(parent, req[1]);

            if (rootU == rootV) {
                result.push_back(true);
                continue;
            }

            bool canConnect = true;
            for (const auto& res : restrictions) {
                int rootX = find(parent, res[0]);
                int rootY = find(parent, res[1]);
                if ((rootU == rootX && rootV == rootY) || (rootU == rootY && rootV == rootX)) {
                    canConnect = false;
                    break;
                }
            }

            if (canConnect) {
                unite(parent, rootU, rootV);
                result.push_back(true);
            } else {
                result.push_back(false);
            }
        }

        return result;
    }
};
