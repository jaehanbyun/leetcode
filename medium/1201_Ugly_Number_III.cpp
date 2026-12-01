class Solution {
private:
    long long gcdll(long long x, long long y) {
        if (y == 0) return x;

        return gcdll(y, x % y);
    }

    long long lcmll(long long x, long long y) {
        return x / gcdll(x, y) * y;
    }

    long long countUgly(long long x, long long a, long long b, long long c,
        long long ab, long long bc, long long ac, long long abc) {
        int count = x/a + x/b + x/c 
            - x/ab - x/bc - x/ac 
            + x/abc;
        return count;
    }

public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long ab = lcmll(a, b);
        long long bc = lcmll(b, c);
        long long ac = lcmll(a, c);
        long long abc = lcmll(ab, c);

        long long lo = 1, hi = 2e9;    
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (countUgly(mid, a, b, c, ab, bc, ac, abc) >= n) hi = mid;
            else lo = mid + 1;
        }
        
        return (int)lo;
    }
};