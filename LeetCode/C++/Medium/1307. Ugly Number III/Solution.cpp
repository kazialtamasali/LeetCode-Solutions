class Solution {
private:
    long long gcd(long long a, long long b) {
        return b == 0 ? a : gcd(b, a % b);
    }

    long long lcm(long long a, long long b) {
        return (a / gcd(a, b)) * b;
    }

    // Returns count of ugly numbers <= x
    long long count(long long x, long long a, long long b, long long c, 
                    long long ab, long long ac, long long bc, long long abc) {
        return (x / a) + (x / b) + (x / c) 
             - (x / ab) - (x / ac) - (x / bc) 
             + (x / abc);
    }

public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long la = a, lb = b, lc = c;
        long long ab = lcm(la, lb);
        long long ac = lcm(la, lc);
        long long bc = lcm(lb, lc);
        long long abc = lcm(ab, lc);

        long long low = 1, high = 2e9, ans = high;

        while (low <= high) {
            long long mid = low + (high - low) / 2;
            if (count(mid, la, lb, lc, ab, ac, bc, abc) >= n) {
                ans = mid;
                high = mid - 1; // Try to find a smaller valid number
            } else {
                low = mid + 1;
            }
        }

        return ans;
    }
};