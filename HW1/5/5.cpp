#include <iostream>

using namespace std;

int main(){
    int n;
    cin >> n;
    int* power = new int[n];
    for (int i = 0; i < n; i++)
    {
        cin >> power[i];
    }
    int* dp = new int[n + 1];
    dp[n] = 0;
    dp[n-1] = 1;
    for (int i = n - 2; i >= 0; i--)
    {
        int count = n - i - 1;
        if(power[i] > count)
        {
            dp[i] = dp[i+1] + 1;
        }
        else
        {
            dp[i] = min(dp[i+power[i]+1], dp[i+1] + 1);
        }
    }
    cout << dp[0];
    
return 0;
}