class Solution {
private:
    vector<int> kahn(int n, const vector<vector<int>>& adj, vector<int>& indeg) {
        queue<int> q;
        for (int i=0; i<indeg.size(); ++i) {
            if (indeg[i] == 0) q.push(i);
        }

        vector<int> order;
        while (!q.empty()) {
            int cur = q.front();
            q.pop();
            order.push_back(cur);
            for (int nxt: adj[cur]) {
                indeg[nxt]--;
                if (indeg[nxt] == 0) q.push(nxt);
            }
        }
        if (order.size() != n) return {};
        return order;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = m;
                m += 1;
            }
        }

        vector<vector<int>> itemAdj(n), groupAdj(m);
        vector<int> itemIndeg(n, 0), groupIndeg(m, 0);

        for (int i = 0; i < n; ++i) {
            for (int prev : beforeItems[i]) {
                itemAdj[prev].push_back(i);
                itemIndeg[i]++;
                
                if (group[prev] != group[i]) {
                    groupAdj[group[prev]].push_back(group[i]);
                    groupIndeg[group[i]]++;
                }
            }
        }

        vector<int> itemOrder  = kahn(n, itemAdj, itemIndeg);
        vector<int> groupOrder = kahn(m, groupAdj, groupIndeg);
        if (itemOrder.empty() || groupOrder.empty()) return {};

        vector<vector<int>> members(m);
        for (int item: itemOrder) {
            members[group[item]].push_back(item);
        }

        vector<int> answer;
        for (int g: groupOrder) {
            for (int item: members[g]) {
                answer.push_back(item);
            }
        }
        return answer;
    }
};