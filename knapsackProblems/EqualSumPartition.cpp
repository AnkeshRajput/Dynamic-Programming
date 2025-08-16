/*
----------------------------------------
📘 Equal Sum Partition Problem
----------------------------------------
Given an array `nums`, check if it can be partitioned 
into TWO subsets such that the sum of both subsets is equal.

👉 Key Idea:
- Let total sum = S
- If S is odd → ❌ not possible
- If S is even → check if a subset with sum = S/2 exists
  (This reduces to the Subset Sum Problem).
----------------------------------------
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int n = nums.size();
        int S = accumulate(nums.begin(), nums.end(), 0);

        // If total sum is odd, cannot partition into 2 equal subsets
        if (S % 2 != 0) return false;

        int target = S / 2;

        // DP: dp[i][j] = true if sum j can be formed with first i elements
        vector<vector<bool>> dp(n+1, vector<bool>(target+1, false));

        // Base case: sum = 0 is always possible
        for (int i = 0; i <= n; i++) {
            dp[i][0] = true;
        }

        // Fill DP
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= target; j++) {
                if (nums[i-1] <= j) {
                    dp[i][j] = dp[i-1][j] || dp[i-1][j - nums[i-1]];
                } else {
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
    vector<int> nums = {1, 5, 11, 5};

    cout << "Array: [1, 5, 11, 5]\n";
    cout << "Can be partitioned into equal sum subsets? "
         << (sol.canPartition(nums) ? "Yes" : "No") << endl;

    return 0;
}

/*
----------------------------------------
🧮 Example Walkthrough
Input:
nums = [1, 5, 11, 5]

Total sum = 22 (even)
Target = 22/2 = 11

Subset with sum 11 exists → [11] or [5, 5, 1]

Output:
Yes
----------------------------------------
*/
