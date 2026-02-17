#include <iostream>

using namespace std;

const int MAXN = 20;
int g[MAXN][MAXN];
long long int d[MAXN][MAXN][MAXN + 1];
bool is_exist[MAXN];
int count = 0;

bool assp(int n, int max_distance)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {    
            d[i][j][0] = g[i][j];
            if (!is_exist[i] || !is_exist[j])
                d[i][j][0] = 2147483647;
        }
    }
    for (int k = 1; k <= n; k++)
    {
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                d[i][j][k] = min(d[i][j][k-1], d[i][k-1][k-1] + d[k-1][j][k-1]);
            }
        }
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if(is_exist[i] && is_exist[j])
                if (d[i][j][n] > max_distance)
                    return false;
    
    return true;
}

void state(int n, int s, int max_distance){
    if(s == n)
    {
        if(assp(n, max_distance))
            count++;
        return;
    }
    is_exist[s] = false;
    state(n, s + 1, max_distance);
    is_exist[s] = true;
    state(n, s + 1, max_distance);
}

int main(){

    int n, m, max_distance;
    cin >> n >> m >> max_distance;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            g[i][j] = 2147483647;
        }
        g[i][i] = 0;
    }
    for (int i = 0; i < m; i++)
    {
        int u, v, e;
        cin >> u >> v >> e;
        g[u][v] = min(g[u][v], e);
        g[v][u] = min(g[v][u], e);
    }
    for (int i = 0; i < n; i++)
    {
        is_exist[i] = true;
    }
    state(n, 0, max_distance);
    cout << count;

return 0;
}