class Solution {
public:
    vector<vector<int>> buildGraph(int n, vector<vector<int>>& pairs) {
        vector<vector<int>> adj(n);
        for (auto& p : pairs) {
            adj[p[0]].push_back(p[1]);
            adj[p[1]].push_back(p[0]);
        }
        return adj;
    }

    vector<int> collectComponent(int start, vector<vector<int>>& adj,
                                 vector<bool>& visited) {
        vector<int> comp;
        queue<int> q;
        q.push(start);
        visited[start] = true;

        while (!q.empty()) {
            int cur = q.front(); q.pop();
            comp.push_back(cur);              

            for (int next : adj[cur]) {
                if (!visited[next]) {
                    visited[next] = true;
                    q.push(next);
                }
            }
        }
        return comp;
    }

    void placeSorted(string& s, vector<int>& comp) {
        sort(comp.begin(), comp.end());       

        string chars;
        for (int idx : comp) {
            chars += s[idx];                  
        }
        sort(chars.begin(), chars.end());     

        for (int k = 0; k < comp.size(); k++) {
            s[comp[k]] = chars[k];
        }
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        vector<vector<int>> adj = buildGraph(n, pairs);
        vector<bool> visited(n, false);

        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                vector<int> comp = collectComponent(i, adj, visited);
                placeSorted(s, comp);
            }
        }
        return s;
    }
};