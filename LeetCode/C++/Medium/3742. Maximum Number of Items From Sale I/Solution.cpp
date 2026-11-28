#include <vector>
#include <algorithm>
#include <climits>

class Solution {
public:
    int maximumSaleItems(std::vector<std::vector<int>>& items, int budget) {
        // Find the minimum price among all items to spend leftover budget efficiently
        int mn = INT_MAX;
        for (const auto& item : items) {
            mn = std::min(mn, item[1]);
        }

        // dp[c] will store the max items obtained by spending *exactly* c on first purchases
        std::vector<int> dp(budget + 1, -1);
        dp[0] = 0;

        for (const auto& item : items) {
            int factor = item[0];
            int price = item[1];

            // Count how many items have a factor that is a multiple of `factor`
            int cnt = 0;
            for (const auto& jItem : items) {
                if (jItem[0] % factor == 0) {
                    cnt++;
                }
            }

            // 0/1 knapsack update (iterate backwards to use each item's first purchase once)
            for (int b = budget; b >= price; --b) {
                if (dp[b - price] != -1) {
                    dp[b] = std::max(dp[b], dp[b - price] + cnt);
                }
            }
        }

        // For each possible spend amount `i`, add remaining budget spent on the cheapest item
        int max_items = 0;
        for (int i = 0; i <= budget; ++i) {
            if (dp[i] != -1) {
                int extra = (budget - i) / mn;
                max_items = std::max(max_items, dp[i] + extra);
            }
        }

        return max_items;
    }
};