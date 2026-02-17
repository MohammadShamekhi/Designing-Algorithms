#include <iostream>

using namespace std;

int main(){
    int n, m;
    cin >> n >> m;
    string s1, s2;
    cin >> s1 >> s2;
    
    int** dp = new int*[n+1];
    for (int i = 0; i < n + 1; i++)
    {
        dp[i] = new int[m+1]; 
    }

    for (int i = 0; i < n + 1; i++)
    {
        dp[i][0] = 0;
        dp[0][i] = 0;
    }

    for (int i = 1; i < n + 1; i++)
    {
        for (int j = 1; j < m + 1; j++)
        {
            if (s1[i-1] == s2[j-1])
            {
                dp[i][j] = dp[i-1][j-1] + 1;
            }
            else
            {
                dp[i][j] = max(dp[i][j-1], dp[i-1][j]);
            }
        }
        
    }
    
    cout << dp[n][m];

return 0;
}

