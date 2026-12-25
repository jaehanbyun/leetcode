class Solution {
public:
    int flipLights(int n, int presses) {
        n = min(n, 6);
        set<string> seen;
        for (int mask=0; mask<16; mask++) {
            int cnt = __builtin_popcount(mask);
            
            if (cnt > presses) continue;
            if ((presses - cnt) % 2 != 0) continue;
            
            string state = simulate(n, mask);
            seen.insert(state);
        }
        return seen.size();
    }

    string simulate(int n, int mask) {
        string bulbs(n, '1');
        for (int i=1; i<=n; ++i) {
            int light = 1;
            
            if (mask & (1 << 0)) light ^= 1;
            if ((mask & (1 << 1)) && i % 2 == 0) light ^= 1;
            if ((mask & (1 << 2)) && i % 2 == 1) light ^= 1;
            if ((mask & (1 << 3)) && i % 3 == 1) light ^= 1;
            
            bulbs[i - 1] = light + '0';
        }
        return bulbs;
    }
};