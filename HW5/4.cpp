#include <iostream>

using namespace std;

const int MAXN = 2000;
long long int L[MAXN][MAXN];

void shortest_path(int n){

    long long new_L[MAXN][MAXN];
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            long long int cost = 2147483647;
            for (int k = 0; k < n; k++)
            {   
                if (L[i][k] + L[k][j] < cost)
                {
                    cost = L[i][k] + L[k][j];
                }
            }
            new_L[i][j] = cost;
        }
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            L[i][j] = new_L[i][j];
        }
    }
return;
}

int main(){

    int n, m, treshold;
    cin >> n >> m >> treshold;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            L[i][j] = 2147483647;
        }
    }
    for (int i = 0; i < n; i++)
    {
        L[i][i] = 0;
    }
    for (int i = 0; i < m; i++)
    {
        int u, v, e;
        cin >> u >> v >> e;
        L[u][v] = e;
        L[v][u] = e;
    }
    for (int i = 1; i < n - 1; i *= 2)
    {
        shortest_path(n);
    }
    int cost = n + 1;
    int ans = 0;
    for (int i = 0; i < n; i++)
    {
        int cnt = 0;
        for (int j = 0; j < n; j++)
        {
            if (L[i][j] <= treshold)
            {
                cnt++;
            }
            
        }
        if (cnt <= cost)
        {
            ans = i;
            cost = cnt;
        }
        
    }
    cout << ans;

return 0;
}