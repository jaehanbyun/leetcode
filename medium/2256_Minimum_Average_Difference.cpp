class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        long long total = accumulate(nums.begin(), nums.end(), 0LL);

        long long leftSum = 0;
        int ansIdx = 0;
        long long minDiff = LLONG_MAX;

        for (int i = 0; i < n; ++i) {
            leftSum += nums[i];
            long long leftAvg = leftSum / (i + 1);
            long long rightCnt = n - i - 1;
            long long rightAvg = rightCnt ? (total - leftSum) / rightCnt : 0;

            long long diff = llabs(leftAvg - rightAvg);
            if (diff < minDiff) {
                minDiff = diff;
                ansIdx = i;
            }
        }
        return ansIdx;
    }
};