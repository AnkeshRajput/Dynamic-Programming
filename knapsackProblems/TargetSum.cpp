/*
----------------------------------------
📘 Target Sum Problem
----------------------------------------
Problem:
You are given an array `nums` and an integer `target`.
Assign '+' or '-' signs to each element such that the 
expression evaluates to `target`. 

Return the COUNT of different ways.

----------------------------------------
🔑 Key Idea (Convert to Subset Sum):
- Suppose subset S1 has '+' signs and subset S2 has '-' signs.
- Equation: S1 - S2 = target
- Also: S1 + S2 = total sum (S)

=> 2*S1 = target + S
=> S1 = (target + S) / 2

⚠️ Conditions:
- (target + S) must be even
- target ≤ S

So the problem reduces to:
👉 Count subsets with sum = (target + S) / 2
----------------------------------------
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int n = nums.size();
        int S = accumulate(nums.begin(), nums.end(), 0);

        // Check feasibility
        if ((S + target) % 2 != 0 || abs(target) > S) return 0;

        int subsetSum = (S + target) / 2;

        // Count subsets with sum = subsetSum
        vector<vector<int>> dp(n+1, vector<int>(subsetSum+1, 0));

        // Base case: 1 way to form sum=0 (empty subset)
        for (int i = 0; i <= n; i++) {
            dp[i][0] = 1;
        }

        for (int i = 1; i <= n; i++) {
            for (int j = 0; j <= subsetSum; j++) {
                if (nums[i-1] <= j) {
                    dp[i][j] = dp[i-1][j] + dp[i-1][j - nums[i-1]];
                } else {
                    dp[i][j] = dp[i-1][j];
                }
            }
        }

        return dp[n][subsetSum];
    }
};

int main() {
    Solution sol;

    // Example test
    vector<int> nums = {1, 1, 2, 3};
    int target = 1;

    cout << "Array: [1, 1, 2, 3], Target = 1\n";
    cout << "Number of ways = "
         << sol.findTargetSumWays(nums, target) << endl;

    return 0;
}

/*
----------------------------------------
🧮 Example Walkthrough
Input:
nums = [1, 1, 2, 3], target = 1

Total sum S = 7
S1 = (target + S) / 2 = (1 + 7) / 2 = 4

So → count subsets with sum = 4

Subsets with sum=4:
- [1, 3]
- [1, 3] (other 1 used)
- [1, 1, 2]

Total = 3

Output:
3
----------------------------------------
*/
