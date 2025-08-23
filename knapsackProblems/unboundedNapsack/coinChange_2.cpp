#include<iostream>
#include<vector>
using namespace std;

/*
🎯 Question: Coin Change II
Given coins[] (infinite supply) and an amount,
find total number of ways to make the amount.

👉 Task:
- Count combinations (order doesn’t matter).
- Use DP (memoization).
- Choices: take current coin (unlimited) OR skip it.

📝 Example Dry Run:
coins = {1, 2, 5}, amount = 5

Possible ways:
1) 1+1+1+1+1
2) 1+1+1+2
3) 1+2+2
4) 5
Total = 4 ways

So, answer = 4 ✅
*/

class Solution {
public:
    // Recursive + Memoization solution for Coin Change II

    // Function: solve(i, amount, coins, memo)
    // i -> current coin index
    // amount -> remaining target amount
    // coins -> list of coin denominations
    // memo -> DP table to store results
    int solve(int i, int amount, vector<int>& coins, vector<vector<int>>& memo) {
        // Base case: if amount becomes 0 -> 1 valid way found
        if (amount == 0) return 1;

        // Base case: if only 1 coin type is left (i == 0)
        // check if amount can be fully made by this coin
        if (i == 0) return (amount % coins[0] == 0);

        // Memoization check: if already solved, return result
        if (memo[i][amount] != -1) return memo[i][amount];

        // Choice 1: Not taking the current coin
        int notTake = solve(i - 1, amount, coins, memo);

        // Choice 2: Taking the current coin (allowed unlimited times)
        int take = 0;
        if (amount >= coins[i]) take = solve(i, amount - coins[i], coins, memo);

        // Store result in memo table and return
        return memo[i][amount] = take + notTake;
    }

    int change(int amount, vector<int>& coins) {
        int n = coins.size();

        // Initialize memo table with -1
        // dp[i][amt] = number of ways to make amt using coins[0...i]
        vector<vector<int>> memo(n, vector<int>(amount + 1, -1));

        // Start recursion from last coin index (n-1) and target amount
        return solve(n - 1, amount, coins, memo);
    }
};


int main(){
  
  return 0;
}