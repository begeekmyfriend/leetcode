#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        vector<vector<int>> res;
        sort(candidates.begin(), candidates.end());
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
            // Unlike permutations, reverse order iteration is not allowed in
            // combination sum. So we do not need to use a bool vector. Still
            // we use an extra variable to record the last same element to
            // avoid duplicated selection with same elements at same level.
            int last = INT_MIN;
            for (int i = start; i < candidates.size(); i++) {
                if (last != candidates[i]) {
                    stack.push_back(candidates[i]);
                    // Each candidate can only be picked once so it passes i+1
                    dfs(candidates, i + 1, target - candidates[i], res);
                    stack.pop_back();
                }
                last = candidates[i];
            }
        }
    }
};
