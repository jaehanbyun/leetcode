class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();

        if (n == 1) return 1;

        vector<int> left(n, 1);
        vector<int> right(n, 1);

        for (int i = 1; i < n; i++) {
            if (nums[i - 1] <= nums[i]) {
                left[i] = left[i - 1] + 1; 
            } else {
                left[i] = 1;
            }
        }

        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            } else {
                right[i] = 1;
            }
        }

        int ans = 1;

        for (int i = 0; i < n; i++) {
            if (i == 0) {
                ans = max(ans, 1 + right[i + 1]);
                continue;
            }

            if (i == n - 1) {
                ans = max(ans, left[i - 1] + 1);
                continue;
            } 

            if (nums[i - 1] <= nums[i + 1]) {
                ans = max(ans, left[i - 1] + 1 + right[i + 1]);
            } else {
                ans = max(ans, max(left[i - 1] + 1, right[i + 1] + 1));
            }
        }

        return ans;
    }
};