/*
----------------------------------------
📘 Minimum Subset Sum Difference
----------------------------------------
Problem:
Given an array `nums`, partition it into TWO subsets 
such that the difference of their sums is minimized.

----------------------------------------
🔑 Key Idea:
- Let total sum = S
- Divide into two subsets S1 and S2
- Goal: minimize |S1 - S2|
- Equivalent to: minimize (S - 2*S1), where S1 is a subset sum ≤ S/2.

👉 So we find the subset sum closest to S/2 using DP.

----------------------------------------
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minimumDifference(vector<int>& nums) {
        int n = nums.size();
        int S = accumulate(nums.begin(), nums.end(), 0);

        // DP: dp[i][j] = true if sum j can be formed with first i elements
        vector<vector<bool>> dp(n+1, vector<bool>(S+1, false));

        // Base case: sum = 0 is always possible
        for (int i = 0; i <= n; i++) {
            dp[i][0] = true;
        }

        // Fill DP
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= S; j++) {
                if (nums[i-1] <= j) {
                    dp[i][j] = dp[i-1][j] || dp[i-1][j - nums[i-1]];
                } else {
                    dp[i][j] = dp[i-1][j];
                }
            }
        }

        // Find the closest subset sum to S/2
        int mn = INT_MAX;
        for (int j = 0; j <= S/2; j++) {
            if (dp[n][j]) {
                mn = min(mn, S - 2*j);  // difference = |S - 2*S1|
            }
        }

        return mn;
    }
};

int main() {
    Solution sol;

    // Example test
    vector<int> nums = {1, 6, 11, 5};

    cout << "Array: [1, 6, 11, 5]\n";
    cout << "Minimum Subset Sum Difference = "
         << sol.minimumDifference(nums) << endl;

    return 0;
}

/*
----------------------------------------
🧮 Example Walkthrough
Input:
nums = [1, 6, 11, 5]

Total sum = 23
Target ≈ 23/2 = 11

Subset with sum close to 11 = [11], [6,5]

Case 1: S1 = 11 → difference = |23 - 2*11| = 1
Case 2: S1 = 12 → difference = |23 - 2*12| = 1

Output:
1
----------------------------------------
*/
