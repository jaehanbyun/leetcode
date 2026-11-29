class Solution {
public:
    vector<long long> computeBonus(const vector<vector<int>>& items) {
        int n = items.size();

        vector<long long> cnt(n + 1, 0);
        for (auto& it: items) {
            int factor = it[0];
            cnt[factor]++;
        }

        vector<long long> M(n + 1, 0);
        for (int v=1; v<=n; ++v) {
            for (int k=v; k<=n; k+=v) {
                M[v] += cnt[k];
            }
        }

        vector<long long> bonus(n, 0);
        for (int i=0; i<n; ++i) {
            int factor_i = items[i][0];
            bonus[i] = M[factor_i] - 1;
        }

        return bonus;
    }

    pair<long long, long long> buyDoubles(vector<pair<long long, long long>>& groups,
                                          long long budget, long long m) {
        sort(groups.begin(), groups.end());

        long long got = 0;
        long long R = budget;

        for (auto& [p, b]: groups) {
            if (p > 2 * m) break;
            if (b == 0) continue;
            long long t = min(b, R / p);
            if (t == 0) break;
            got += 2 * t;
            R -= t * p;
        }

        return {got, R};
    }

    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        long long m = LLONG_MAX;
        for (auto& it: items) {
            m = min<long long>(m, it[1]);
        }

        vector<long long> bonus = computeBonus(items);

        vector<pair<long long, long long>> groups;
        for (int i=0; i<n; ++i) {
            long long price = items[i][1];
            groups.push_back({price, bonus[i]});
        }

        auto [got, R] = buyDoubles(groups, budget, m);
        got += R / m;

        return (int)got;
    }
};