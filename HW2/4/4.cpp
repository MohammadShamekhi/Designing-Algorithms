#include <iostream>

using namespace std;

int main(){

    int n;
    cin >> n;
    int* b = new int[n + 1];
    for (int i = 1; i <= n; i++)
    {
        cin >> b[i];
    }
    
    int ans = 0;
    for (int i = n / 2; i >= 1; i--)
    {
        int Max = max(b[2*i], b[2*i+1]);
        ans += Max;
        if (Max > b[i])
        {
            b[i] = 0;
        }
        else
        {
            b[i] -= Max;
        }
    }
    
    ans += b[1];
    cout << ans;

return 0;
}