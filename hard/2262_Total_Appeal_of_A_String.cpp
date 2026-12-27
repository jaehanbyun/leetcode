class Solution {
public:
    long long appealSum(string s) {
        vector<int> last(26, -1);
        long long ans = 0;
        long long dp = 0;

        for (int i=0; i<s.size(); ++i) {
            int idx = s[i] - 'a';
            dp += i - last[idx];
            last[idx] = i;
            ans += dp;
        }
        return ans;
    }
};