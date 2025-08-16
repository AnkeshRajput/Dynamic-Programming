/*
----------------------------------------
📘 Count of Subsets with Given Difference
----------------------------------------
Problem:
Given an array `nums` and an integer `diff`,
find the number of subsets that can be divided 
into two groups such that:

S1 - S2 = diff

----------------------------------------
🔑 Key Idea (Relation with Subset Sum):
We know:
    S1 + S2 = total sum (S)
    S1 - S2 = diff

Adding them:
    2*S1 = diff + S
    S1 = (diff + S) / 2

So the problem reduces to:
👉 Count subsets with sum = (diff + S) / 2

⚠️ Conditions:
- (diff + S) must be even
- diff ≤ S
----------------------------------------
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int countSubsetsWithDiff(vector<int>& nums, int diff) {
        int n = nums.size();
        int S = accumulate(nums.begin(), nums.end(), 0);

        // Check feasibility
        if ((diff + S) % 2 != 0 || diff > S) return 0;

        int subsetSum = (diff + S) / 2;

        // DP: count subsets with given sum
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
    int diff = 1;

    cout << "Array: [1, 1, 2, 3], Difference = 1\n";
    cout << "Count of subsets with given difference = "
         << sol.countSubsetsWithDiff(nums, diff) << endl;

    return 0;
}

/*
----------------------------------------
🧮 Example Walkthrough
Input:
nums = [1, 1, 2, 3], diff = 1

Total sum S = 7
S1 = (diff + S) / 2 = (1 + 7)/2 = 4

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
