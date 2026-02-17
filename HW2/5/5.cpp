#include <iostream>
#include <algorithm>

using namespace std;

int main(){

    int n, m;
    cin >> n >> m;
    int* price = new int[n];
    for (int i = 0; i < n; i++)
    {
        cin >> price[i];
    }
    sort(price, price + n);
    int ans = 1;
    int next = price[0];
    for (int i = 1; i < n; i++)
    {
        if (price[i] + next > m)
        {
            break;
        }
        else
        {
            ans ++;
            next = price[i];
        }
    }
    
    cout << ans;

return 0;
}