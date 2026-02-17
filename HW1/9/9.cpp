#include <iostream>

using namespace std;

int r[101];
int b[101];

int main(){
    int t;
    cin >> t;

    for (int x = 0; x < t; x++)
    {
        int n, m;
        cin >> n;
        for (int i = 1; i <= n; i++)
        {
            cin >> r[i];
        }
        cin >> m;
        for (int i = 1; i <= m; i++)
        {
            cin >> b[i];
        }
        int dp[n+1][m+1];
        dp[0][0] = 0;
        for (int i = 1; i <= n; i++)
        {
            dp[i][0] = r[i] + dp[i-1][0];
        }
        for (int j = 1; j <= m; j++)
        {
            dp[0][j] = b[j] + dp[0][j-1];
        }
        
        for (int i = 1; i <= n; i++)
        {
            for (int j = 1; j <= m; j++)
            {
                dp[i][j] = dp[i-1][j-1] + r[i] + b[j];
            }
            
        }
        int Max = 0;
        for (int i = 0; i <= n; i++)
        {
            for (int j = 0; j <= m; j++)
            {
                Max = max(dp[i][j], Max);
            }
        }
        
        cout <<  Max << endl;
    }
    

return 0;
}