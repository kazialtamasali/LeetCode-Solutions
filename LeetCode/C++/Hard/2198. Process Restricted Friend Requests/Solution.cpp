#include <vector>
#include <numeric>

class Solution {
private:
    std::vector<int> parent;

    int find(int i) {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]);
    }

    void unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            parent[root_i] = root_j;
        }
    }

public:
    std::vector<bool> friendRequests(int n, std::vector<std::vector<int>>& restrictions, std::vector<std::vector<int>>& requests) {
        parent.resize(n);
        std::iota(parent.begin(), parent.end(), 0);

        std::vector<bool> result;
        result.reserve(requests.size());

        for (const auto& req : requests) {
            int u = req[0];
            int v = req[1];

            int root_u = find(u);
            int root_v = find(v);

            if (root_u == root_v) {
                result.push_back(true);
                continue;
            }

            bool possible = true;
            for (const auto& rest : restrictions) {
                int x = rest[0];
                int y = rest[1];

                int root_x = find(x);
                int root_y = find(y);

                // Check if merging root_u and root_v violates the restriction
                if ((root_x == root_u && root_y == root_v) || 
                    (root_x == root_v && root_y == root_u)) {
                    possible = false;
                    break;
                }
            }

            if (possible) {
                unite(root_u, root_v);
                result.push_back(true);
            } else {
                result.push_back(false);
            }
        }

        return result;
    }
};