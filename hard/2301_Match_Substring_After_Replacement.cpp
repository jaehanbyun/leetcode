class Solution {
public:
    using Table = unordered_map<char, unordered_set<char>>;

    void buildTable(Table& table, const vector<vector<char>>& mappings) {
        for (auto& m: mappings) {
            table[m[0]].insert(m[1]);
        }
    }
    
    bool matchChar(char a, char b, const Table& table) {
        if (a == b) return true;
        auto it = table.find(a);
        return it != table.end() && it->second.count(b);
    }

    bool matchAt(const string& s, int i, const string& sub, const Table& table) {
        for (int j=0; j<sub.size(); ++j) {
            if (!matchChar(sub[j], s[i+j], table)) return false;
        }
        return true;
    }

    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        Table table;
        buildTable(table, mappings);
        for (int i=0; i<=s.size()-sub.size(); ++i) {
            if (matchAt(s, i, sub, table)) return true;
        }
        return false;
    }
};