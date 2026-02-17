#include <iostream>

using namespace std;

int const rem = 998244353;

int main(){
    
    int n, k;
    cin >> n >> k;

    long long int dp[n+1][k+1];

    for (int i = 0; i <= n; i++)
    {
        for (int j = i; j <= k; j++)
        {
            if (i == 0)
            {
                dp[i][j] = 1;
            }
            else
            {
                dp[i][j] = 0;
            }
        }
    }

    for (int i = 1; i <= n; i++)
    {
        for (int j = 0; j < k; j++)
        {
            long long int sum = 0;
            if (j >= i)
            {
                break;
            } 
            for (int z = 0; z < k; z++)
            {
                int count = (z+1)*(j+1);
                if(count > i || z + j + 1 > k)
                {
                    break;
                }
                sum = (dp[i-count][z] + sum) % rem;
            }
            dp[i][j] = sum;
        }
        
    }
    
    long long int sum = 0;
    for (int j = 0; j < k; j++)
    {
        sum = (dp[n][j] + sum) % rem;
    }
    
    cout << sum;
return 0;
}