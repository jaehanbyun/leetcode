class Solution {
public:
    bool isPrefixString(const string& s, const vector<string>& words) {
        int idx = 0;
        for (const auto& w : words) {
            if (s.compare(idx, w.size(), w) != 0)
                return false;
            idx += w.size();
            if (idx == s.size())
                return true;
        }
        return false;
    }
};