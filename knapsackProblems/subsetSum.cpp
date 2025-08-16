/*
----------------------------------------
📘 Subset Sum Problem
----------------------------------------
Given an array of integers `nums` and a target value,
determine if there exists a subset whose sum is equal 
to the target.

👉 Classic DP problem
👉 Key idea: For each element, we can either 
   - include it, OR 
   - exclude it, 
   and check if target sum is possible.
----------------------------------------
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool subsetSum(vector<int>& nums, int target) {
        int n = nums.size();

        // DP table: dp[i][j] = true if sum j can be formed using first i elements
        vector<vector<bool>> dp(n+1, vector<bool>(target+1, false));

        // Base case: sum 0 is always possible (empty subset)
        for (int i = 0; i <= n; i++) {
            dp[i][0] = true;
        }

        // Fill DP table
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= target; j++) {
                if (nums[i-1] <= j) {
                    // Option 1: include nums[i-1]
                    // Option 2: exclude nums[i-1]
                    dp[i][j] = dp[i-1][j] || dp[i-1][j - nums[i-1]];
                } else {
                    // Cannot include nums[i-1]
                    dp[i][j] = dp[i-1][j];
                }
            }
        }

        return dp[n][target];
    }
};

int main() {
    Solution sol;
    
    // Example test
    vector<int> nums = {3, 34, 4, 12, 5, 2};
    int target = 9;

    cout << "Array: [3, 34, 4, 12, 5, 2]\nTarget = 9\n";
    cout << "Subset sum possible? "
         << (sol.subsetSum(nums, target) ? "Yes" : "No") << endl;

    return 0;
}

/*
----------------------------------------
🧮 Example Walkthrough
Input:
nums = [3, 34, 4, 12, 5, 2], target = 9

Possible subset = [4, 5]

Output:
Yes
----------------------------------------
*/
