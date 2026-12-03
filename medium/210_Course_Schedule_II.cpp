class Solution {
private:
    void buildGraph(const vector<vector<int>>& pre, vector<vector<int>>& adj, vector<int>& indeg) {
        for (auto& p: pre) {
            int course = p[0];
            int need = p[1];

            adj[need].push_back(course);
            indeg[course]++;
        }
    }

    vector<int> kahn(int n, const vector<vector<int>>& adj, vector<int>& indeg) {
        queue<int> q;
        for (int i=0; i<n; ++i) {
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
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        vector<int> indeg(numCourses, 0);

        buildGraph(prerequisites, adj, indeg);
        return kahn(numCourses, adj, indeg);
    }
};