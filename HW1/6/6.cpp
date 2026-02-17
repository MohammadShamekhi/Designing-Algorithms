#include <iostream>
#include <algorithm>

using namespace std;

int main(){
    int n;
    cin >> n;

    int arr[n];
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    sort(arr, arr + n);
    
    int count[n];
    int k = 1;
    count[0] = 0; 
    for (int i = 0; i < n; i++)
    {
        if (arr[i] < 0)
        {
            continue;
        }
        if (arr[i] == k-1)
        {
            count[k-1] ++;
        }
        else
        {
            if (arr[i] - 1 != k - 1)
            {
                break;
            }
            
            count[k] = 1;
            k++;
        }
    }
    
    if (count[0] == 0)
    {
        cout << 0;
        return 0;
    }
    
    int* dp = new int[k];
    dp[k-1] = (count[k-1] - 1) * k + k - 1;
    for (int i = k - 2; i >= 0; i--)
    {
        int minimum = 2147483647;
        for (int j = i + 1; j < k; j++)
        {
            minimum = min(minimum, (count[i] - 1) * j + i + dp[j]);
        }
        dp[i] = min(minimum, (count[i] - 1) * k + i);
    }
    cout << dp[0];
    
return 0;
}