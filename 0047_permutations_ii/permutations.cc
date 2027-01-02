#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    vector<vector<int>> permuteUnique(vector<int>& nums) {
        vector<vector<int>> res;
        vector<bool> used(nums.size());
        sort(nums.begin(), nums.end());
        dfs(nums, used, res);
        return res;
    }

private:
    vector<int> stack;
    void dfs(vector<int>& nums, vector<bool>& used, vector<vector<int>>& res) {
        if (stack.size() == nums.size()) {
            res.push_back(stack);
        } else {
            // Reverse order is allowed in permutation so at each level it
            // could search from [0] except from the selected[used] ones. Note
            // we should apply used array mark to erase duplicated elements at
            // differnt levels since the start indicator of loop is always
            // from [0].
            for (int i = 0; i < nums.size(); i++) {
                if (!used[i]) {
                    if (i > 0 && !used[i - 1] && nums[i - 1] == nums[i]) {
                        // The !used[i - 1] condition means reverse order of
                        // duplicated adjacent elements picked at different
                        // levels is not allowed in all the permutations.
                        continue;
                    }
                    stack.push_back(nums[i]);
                    used[i] = true;
                    dfs(nums, used, res);
                    stack.pop_back();
                    used[i] = false;
                }
            }
        }
    }
};
