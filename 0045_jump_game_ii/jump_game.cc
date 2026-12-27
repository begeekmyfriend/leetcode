#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    int jump(vector<int>& nums) {
        int steps = 0;
        int farthest = 0;
        // When we need to get steps, we shall make a search range of [lo, hi].
        // And in each [lo, hi] range there is only one best solution as greedy
        // algorithm so we can make steps++. When we finish searching the [lo, hi]
        // range as indicator lo touches hi, we can move the indicator hi to the
        // farest position as the next search range. Therefor the count of steps is
        // equal to the number of search ranges. Last but not least, set condition
        // lo < size - 1 to avoid overflow. */
        for (int lo = 0, hi = 0; lo < nums.size() - 1; lo++) {
            farest = max(i + nums[i], farest);
            if (i == hi) {
                hi = farest;
                steps++;
            }
        }

        return steps;
    }
};
