#include <iostream>
#include <vector>
using namespace std;

double knapsack01_MemDP(vector<vector<int>>& items, int W, int n, vector<vector<int>> &dp){
    if(n == 0 || W == 0){
        return 0;
    }
    if(dp[n][W] != -1){
        return dp[n][W];
    }
    int val = items[n - 1][0];
    int wt = items[n - 1][1];
    if(wt <= W){
        int include = val + knapsack01_MemDP(items, W - wt, n - 1, dp);
        int exclude = knapsack01_MemDP(items, W, n - 1, dp);
        return dp[n][W] = max(include, exclude);
    }else{
        return dp[n][W] = knapsack01_MemDP(items, W, n - 1, dp);
    }
}

double knapsack01_TabDP(vector<vector<int>>& items, int W, int n){
    vector<vector<int>> dpTab(n + 1, vector<int>(W + 1, 0));

    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= W; j++){
            int val = items[i - 1][0];
            int wt = items[i - 1][1];

            if(wt <= j){
                dpTab[i][j] = max(val + dpTab[i -1][j - wt], dpTab[i - 1][j]);
            }else{
                dpTab[i][j] = dpTab[i - 1][j];  
            }
        }
    }
    return dpTab[n][W];
}

int main(){
    vector<vector<int>> items = {
        {20 , 2},
        {30 , 3},
        {50 , 4},
        {60 , 5},
        {100 , 9},
    };
    int W = 10;
    int n = items.size();

    vector<vector<int>> dp(n + 1, vector<int>(W + 1, -1));

    cout << "Knapsack by Memoization : " << knapsack01_MemDP(items, W, items.size(), dp);
    cout<<endl;
    cout<< "Knapsack by Tabulation : " << knapsack01_TabDP(items, W, items.size());

    return 0;
}
