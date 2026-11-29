class Solution {
public:
    vector<int> computeBonus(const vector<vector<int>>& items) {
        int n = items.size();
        vector<int> bonus(n, 0);
        for (int i=0; i<n; ++i) {
            for (int j=0; j<n; ++j) {
                if (j != i && items[j][0] % items[i][0] == 0) {
                    bonus[i]++;
                }
            }
        }
        return bonus;
    }

    vector<int> firstBuyKnapsack(const vector<vector<int>>& items,
                                 const vector<int>& bonus, int budget) {
        vector<int> dp(budget + 1, 0);
        for (int i=0; i<items.size(); ++i) {
            int price_i = items[i][1];
            for (int b=budget; b>=price_i; --b) {
                dp[b] = max(dp[b], dp[b - price_i] + 1 + bonus[i]);
            }
        }
        return dp;
    }

    int combine(const vector<int>& dp, int budget, int minPrice) {
        int best = 0;
        for (int b=0; b<=budget; ++b) {
            int cand = dp[b] + (budget - b) / minPrice;
            best = max(cand, best);
        }
        return best;
    }

    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        vector<int> bonus = computeBonus(items);

        int minPrice = INT_MAX;
        for (auto& it: items) {
            minPrice = min(minPrice, it[1]);
        }

        vector<int> dp = firstBuyKnapsack(items, bonus, budget);
        return combine(dp, budget, minPrice);
    }
};