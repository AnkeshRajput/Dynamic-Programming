/*
   Problem: 322. Coin Change (LeetCode)

   Goal:
   Given coins of different denominations and a target amount,
   return the minimum number of coins that make up the amount.
   If it's not possible, return -1.

   Approach:
   → Dynamic Programming (2D DP Table)
   → Similar to Unbounded Knapsack
   → dp[i][j] = minimum coins needed to form amount j using first i coins
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        int n = coins.size();
        const int INF = 1e9;  // large value to represent "impossible"

        // Step 1: Create DP table of size (n+1) x (amount+1)
        vector<vector<int>> dp(n+1, vector<int>(amount+1, INF));

        // Step 2: Base case - to form amount 0 → 0 coins needed
        for (int i = 0; i <= n; i++) {
            dp[i][0] = 0;
        }

        // Step 3: Fill the table row by row
        for (int i = 1; i <= n; i++) {          // Loop over coins
            for (int j = 1; j <= amount; j++) { // Loop over amounts
                if (coins[i-1] <= j) {
                    // Choice 1: Don't take current coin → dp[i-1][j]
                    // Choice 2: Take current coin → 1 + dp[i][j - coins[i-1]]
                    dp[i][j] = min(dp[i-1][j], 1 + dp[i][j - coins[i-1]]);
                } else {
                    // Coin is too large → skip it
                    dp[i][j] = dp[i-1][j];
                }
            }
        }

        // Step 4: Result is in dp[n][amount]
        return dp[n][amount] >= INF ? -1 : dp[n][amount];
    }
};

/*
   Example:
   Input: coins = [1,2,5], amount = 11
   Output: 3
   Explanation: 11 = 5 + 5 + 1
*/

int main() {
    Solution sol;
    vector<int> coins = {1, 2, 5};
    int amount = 11;

    cout << "Minimum coins needed: " << sol.coinChange(coins, amount) << endl;
    return 0;
}
