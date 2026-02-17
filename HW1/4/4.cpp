#include <iostream>

using namespace std;

int main(){
    int n;
    cin >> n;
    int* cake = new int[n];
    for (int i = 0; i < n; i++)
    {
        cin >> cake[i];
    }

    int dp[n][2];
    dp[0][0] = 0;
    dp[0][1] = cake[0];
    int x, y = 0;

    for (int i = 1; i < n; i++)
    {
        dp[i][0] = max(dp[i-1][0], dp[i-1][1]);
        dp[i][1] = dp[i-1][0] + cake[i];
    }
    x = dp[n-1][0];

    dp[0][0] = 0;
    dp[0][1] = 0;
    for (int i = 1; i < n; i++)
    {
        dp[i][0] = max(dp[i-1][0], dp[i-1][1]);
        dp[i][1] = dp[i-1][0] + cake[i];
    }
    y = dp[n-1][1];

    if (n == 1)
        cout << cake[0];
    else
        cout << max(x, y);
    
return 0;
}