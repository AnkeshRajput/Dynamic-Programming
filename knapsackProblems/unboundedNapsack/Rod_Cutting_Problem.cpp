/*
   Problem: Rod Cutting Problem (Unbounded Knapsack variation)

   Goal:
   Given a rod of length n and an array of prices (price[i] is the price of a rod of length i+1),
   determine the maximum profit by cutting up the rod and selling the pieces.

   Approach:
   → Dynamic Programming (2D DP Table)
   → Similar to Unbounded Knapsack
   → dp[i][j] = maximum profit using first i lengths to cut rod of length j
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int cutRod(vector<int>& price, int n) {
        // Step 1: Create length array [1, 2, 3, ..., n]
        vector<int> length(n);
        for (int i = 0; i < n; i++) {
            length[i] = i + 1;
        }

        // Step 2: Create DP table (n+1) x (n+1)
        vector<vector<int>> dp(n+1, vector<int>(n+1, 0));

        // Step 3: Fill the table
        for (int i = 1; i <= n; i++) {          // iterate over pieces
            for (int j = 1; j <= n; j++) {      // iterate over rod length
                if (length[i-1] <= j) {
                    // Choice 1: Don't take this piece → dp[i-1][j]
                    // Choice 2: Take this piece → price[i-1] + dp[i][j - length[i-1]]
                    dp[i][j] = max(dp[i-1][j], price[i-1] + dp[i][j - length[i-1]]);
                } else {
                    // Piece length is too big → skip
                    dp[i][j] = dp[i-1][j];
                }
            }
        }

        // Step 4: Answer is in dp[n][n]
        return dp[n][n];
    }
};

/*
   Example:
   Input: n = 8, price = [1,5,8,9,10,17,17,20]
   Output: 22
   Explanation:
   Cut rod into lengths 2 and 6 → profit = 5 + 17 = 22
*/

int main() {
    Solution sol;
    vector<int> price = {1, 5, 8, 9, 10, 17, 17, 20};
    int n = price.size();

    cout << "Maximum Profit: " << sol.cutRod(price, n) << endl;
    return 0;
}
