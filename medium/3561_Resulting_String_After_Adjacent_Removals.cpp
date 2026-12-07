class Solution {
public:
    string resultingString(string s) {
        string st;
        for (char c: s) {
            if (!st.empty() && isConsecutive(st.back(), c)) {
                st.pop_back();
            } else {
                st.push_back(c);
            }
        }
        return st;
    }

private:
    bool isConsecutive(char a, char b) {
        int d = abs(a - b);
        return d == 1 || d == 25;
    }
};