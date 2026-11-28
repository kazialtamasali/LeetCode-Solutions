#include <vector>
#include <algorithm>
#include <map>

class Solution {
public:
    int maximumSaleItems(std::vector<std::vector<int>>& items, int budget) {
        int n = items.size();
        
        // Step 1: Find the absolute cheapest item price and max factor
        long long cheapest_price = 2e18;
        int max_factor = 0;
        for (int i = 0; i < n; ++i) {
            cheapest_price = std::min(cheapest_price, (long long)items[i][1]);
            max_factor = std::max(max_factor, items[i][0]);
        }
        
        // Step 2: Count frequencies of each factor and calculate multiple sums (sieve)
        std::vector<int> factor_count(max_factor + 1, 0);
        for (int i = 0; i < n; ++i) {
            factor_count[items[i][0]]++;
        }
        
        std::vector<int> multiple_sum(max_factor + 1, 0);
        for (int f = 1; f <= max_factor; ++f) {
            if (factor_count[f] == 0) continue;
            for (int m = f; m <= max_factor; m += f) {
                multiple_sum[f] += factor_count[m];
            }
        }
        
        // Step 3: Map each profitable cost to its available count of value-2 units
        // A value-2 unit is only worth considering if its price <= 2 * cheapest_price
        std::map<long long, long long> cost_count;
        for (int i = 0; i < n; ++i) {
            long long factor = items[i][0];
            long long price = items[i][1];
            
            // gain is the number of distinct other items whose factor is a multiple
            long long gain = multiple_sum[factor] - 1; 
            
            if (gain > 0 && price <= 2 * cheapest_price) {
                cost_count[price] += gain;
            }
        }
        
        long long total_items = 0;
        long long remaining_budget = budget;
        
        // Step 4: Greedily buy the value-2 units from cheapest cost to most expensive cost
        for (auto const& [price, count] : cost_count) {
            if (remaining_budget <= 0) break;
            
            long long take = std::min(count, remaining_budget / price);
            if (take > 0) {
                total_items += take * 2;
                remaining_budget -= take * price;
            }
        }
        
        // Step 5: Spend any remaining budget entirely on the absolute cheapest item (value-1 units)
        if (remaining_budget > 0) {
            total_items += remaining_budget / cheapest_price;
        }
        
        return total_items;
    }
};