/*
----------------------------------------
📘 Count of Subsets with Given Sum
----------------------------------------
Given an array of integers `nums` and an integer `target`,
find the COUNT of subsets whose sum is equal to `target`.

👉 Difference from Subset Sum:
- Subset Sum only checks if possible (true/false).
- This problem counts HOW MANY such subsets exist.

----------------------------------------
🔑 Approach (Dynamic Programming):
- dp[i][j] = number of subsets from first i elements 
             that form sum j.
- Transition:
    If nums[i-1] <= j:
        dp[i][j] = dp[i-1][j] + dp[i-1][j - nums[i-1]]
    Else:
        dp[i][j] = dp[i-1][j]

----------------------------------------
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int countSubsetSum(vector<int>& nums, int target) {
        int n = nums.size();

        // DP table
        vector<vector<int>> dp(n+1, vector<int>(target+1, 0));

        // Base case: There is always 1 way to form sum=0 → empty subset
        for (int i = 0; i <= n; i++) {
            dp[i][0] = 1;
        }

        // Fill DP
        for (int i = 1; i <= n; i++) {
            for (int j = 0; j <= target; j++) {
                if (nums[i-1] <= j) {
                    // Include nums[i-1] + Exclude nums[i-1]
                    dp[i][j] = dp[i-1][j] + dp[i-1][j - nums[i-1]];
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
    vector<int> nums = {1, 2, 3, 3};
    int target = 6;

    cout << "Array: [1, 2, 3, 3]\nTarget = 6\n";
    cout << "Count of subsets with sum = 6: "
         << sol.countSubsetSum(nums, target) << endl;

    return 0;
}

/*
----------------------------------------
🧮 Example Walkthrough
Input:
nums = [1, 2, 3, 3], target = 6

Possible subsets with sum = 6:
- [1, 2, 3]
- [1, 2, 3]  (the other 3)
- [3, 3]

Total = 3

Output:
3
----------------------------------------
*/
