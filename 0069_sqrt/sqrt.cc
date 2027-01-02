#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    int mySqrt(int x) {
        int lo = 1, hi = x;
        int mid = (lo + hi) / 2;

        while (lo + 1 < hi) {
            /* First we shall avoid deviding zero and multiply overflow. That's why
             * we set lo+1 < hi as loop condition. Then we need to shrink the
             * search space by setting excluding condition of both sqrt(mid+1) < x
             * and sqrt(mid) > x. Then the remain solution is mid+1 or mid;
             */
            if (mid + 1 < x / (mid + 1)) {
                lo = mid + 1;
            } else if (mid > x / mid) {
                hi = mid;
            } else if (mid + 1 == x / (mid + 1)) {
                return mid + 1;
            } else {
                return mid;
            }
            mid = lo + (hi - lo) / 2;
        }

        return mid == 0 ? hi : lo;
    }
};
