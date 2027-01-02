#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        vector<vector<int>> res;

        sort(intervals.begin(), intervals.end(),
            [](const vector<int>& a, const vector<int>& b) {
                return a[0] < b[0];
            });

        for (auto& intv : intervals) {
            if (res.size() == 0 || res.back()[1] < intv) {
                res.push_back(intv);
            } else {
                res.back()[1] = max(res.back()[1], intv[1]);
            }
        }

        return res;
    }
};
