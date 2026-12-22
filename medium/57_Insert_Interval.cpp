class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        vector<vector<int>> ans;
        int i = 0;

        int x = newInterval[0], y = newInterval[1];

        // 신규 구간보다 왼쪽에 있는 구간 추가
        while (i < intervals.size() && intervals[i][1] < x) {
            ans.push_back(intervals[i]);
            i++;
        }

        // 신규 구간과 겹치는 구간 병합
        while (i < intervals.size() && intervals[i][0] <= y) {
            x = min(x, intervals[i][0]);
            y = max(y, intervals[i][1]);
            i++;
        }

        ans.push_back({x, y});

        // 나머지 오른쪽 구간 추가
        while (i < intervals.size()) {
            ans.push_back(intervals[i]);
            i++;
        }

        return ans;
    }
};