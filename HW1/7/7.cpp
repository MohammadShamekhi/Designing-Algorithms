#include <iostream>

using namespace std;

int main(){
    int n, target;
    cin >> n >> target;
    int* a = new int[n];
    int dp [30][1001][2];//0 --> - and 1 --> +

    int max = 0;
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
        max += a[i];
    }
    

    for (int j = 0; j <= max; j++)
    {
        if (j == a[0])
        {
            if (j == 0)
            {
                dp[0][j][1] = 2;
                continue;
            }
            
            dp[0][j][0] = 1;
            dp[0][j][1] = 1;
        }
        else
        {
            dp[0][j][0] = 0;
            dp[0][j][1] = 0;
        }
    }

     for (int i = 1; i < n; i++)
     {
        for (int j = max * -1; j <= max; j++)
        {
            if (j < 0)
            {
                int count = a[i] + j;
                int sign = 1;
                if (count < 0)
                {
                    sign = 0;
                }
                dp[i][abs(j)][0] = dp[i-1][abs(count)][sign];
                count = -1 * a[i] + j;
                if (count < max * -1)
                {
                    continue;
                }
                dp[i][abs(j)][0] += dp[i-1][abs(count)][0];
                
            }
            else
            {
                int count = -1 * a[i] + j;
                int sign = 1;
                if (count < 0)
                {
                    sign = 0;
                }
                dp[i][j][1] = dp[i-1][abs(count)][sign];
                count = a[i] + j;
                if (count > max)
                {
                    continue;
                }
                dp[i][j][1] += dp[i-1][count][1];
            }
            
        }
     }
     
     int sign = 1;
     if (target < 0)
     {
        sign = 0;
     }
     
     cout << dp[n-1][abs(target)][sign];
     

return 0;
}