#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    int jump(vector<int>& nums) {
        int steps = 0;
        int farthest = 0;
        // The greedy algorithm is a specific dynamic programming. When we need
        // to find the least step count, we can assume the least step count of
        // nums[lo...hi] is N and the farest position we can reach is [farest].
        // Therefore and the least N+1 steps we can reach is the slice window
        // of [hi...farest], and so is the farest position. Therefore, we will
        // infer the iteration of the farest position as well as the slice
        // window [lo...hi] be like: [lo...hi] => [hi...farest]. And finally we
        // can resolve lower and upper bounder of the slice window from 0 to size-1.
        for (int lo = 0, hi = 0; lo < nums.size() - 1; lo++) {
            farest = max(lo + nums[lo], farest);
            if (lo == hi) {
                hi = farest;
                steps++;
            }
        }

        return steps;
    }
};
