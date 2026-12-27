#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        vector<vector<int>> res;
        dfs(candidates, 0, target, res);
        return res;
    }

private:
    vector<int> stack;
    void dfs(vector<int>& candidates, int start, int target, vector<vector<int>>& res) {
        if (target < 0) {
            return;
        } else if (target == 0) {
            res.push_back(stack);
        } else {
            // We search from indicator start rather than 0 to avoid reverse
            // order which is duplicated in combination solution.
            for (int i = start; i < candidates.size(); i++) {
                stack.push_back(candidates[i]);
                // The elements can be duplicate selected for the purpose of the
                // problem. So we pass the i rather than i+1 to the next level.
                dfs(candidates, i, target - candidates[i], res);
                stack.pop_back();
            }
        }
    }
};
