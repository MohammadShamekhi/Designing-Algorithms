#include<iostream>

using namespace std;

int main(){
    int n;
    cin >> n;
    int* cost = new int[n + 1];
    for (int i = 1; i <= n; i++)
    {
        cin >> cost[i];
    }

    int* dp = new int[n + 1];
    dp[1] = cost[1];

    for (int i = 2; i <= n; i++)
    {
        dp[i] = cost[i];
        for (int j = 1; j <= i / 2; j++)
        {
            dp[i] = max(dp[i], dp[j] + dp[i-j]);
        }
    }

    cout << dp[n];
    
return 0;
}