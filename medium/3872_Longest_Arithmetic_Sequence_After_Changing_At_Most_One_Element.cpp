class Solution {
public:
    struct Info {
        int len;
        int diff;
    };

    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<Info> pre(n), suf(n);
        pre[0] = {1, 0};
        suf[n-1] = {1, 0};

        int ans = 1;

        for (int i = 1; i < n; ++i) {
            int d = nums[i] - nums[i-1];

            if (d == pre[i-1].diff) {
                pre[i] = {pre[i-1].len + 1, d};
            } else {
                pre[i] = {2, d};
            }

            ans = max(ans, pre[i].len);
        }

        for (int i = n-2; i >= 0; --i) {
            int d = nums[i+1] - nums[i];

            if (d == suf[i+1].diff) {
                suf[i] = {suf[i+1].len + 1, d};
            } else {
                suf[i] = {2, d};
            }
        }

        ans = min(n, ans + 1);

        for (int i = 1; i < n-1; ++i) {
            int gap = nums[i+1] - nums[i-1];

            if (gap % 2 != 0) continue;

            int diff = gap / 2;

            const Info& left = pre[i-1];
            const Info& right = suf[i+1];

            if (left.diff == diff && right.diff == diff) {
                ans = max(ans, left.len + 1 + right.len);
            } else if (left.diff == diff) {
                ans = max(ans, left.len + 2);
            } else if (right.diff == diff) {
                ans = max(ans, right.len + 2);
            }
        }

        return ans;
    }
};