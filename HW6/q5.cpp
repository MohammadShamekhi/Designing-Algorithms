#include <iostream>
#include <queue>

using namespace std;

int g[202][202];

bool bfs(int n, int parent[]){

    queue<int> q;
    bool check[n];
    for (int i = 0; i < n; i++)
        check[i] = false;
    q.push(0);
    check[0] = true;
    parent[0] = 0;
    while (q.size() != 0)
    {
        int u = q.front();
        q.pop();
        for (int i = 0; i < n; i++)
        {
            if(g[u][i] != 0 && !check[i])
            {
                q.push(i);
                check[i] = true;
                parent[i] = u;
            }
        }
        if(check[n-1])
            break;    
    }
    return check[n-1];
}

int Ford_Fulkerson(int n){

    int parent[n];
    int f = 0;
    while (bfs(n, parent))
    {
        int v = n-1;
        int e_min = 10000;
        while (v != 0)
        {
            e_min = min(e_min, g[parent[v]][v]);
            v = parent[v];
        }
        v = n-1;
        while (v != 0)
        {
            g[parent[v]][v] -= e_min;
            g[v][parent[v]] += e_min;
            v = parent[v];   
        }
        f += e_min;
    }
    return f;

}

int main(){

    int n, m;
    cin >> n >> m;
    int a[100];
    int b[100];
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
    for (int i = 0; i < n; i++)
    {
        cin >> b[i];
    }
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        g[u][v + n] = 101;
        g[v][u + n] = 101;
    }
    for (int i = 1; i <= n; i++)
    {
        g[0][i] = a[i-1];
        g[i + n][2 * n + 1] = b[i-1];
        g[i][i+n] = 101;
    }
    int sum_a = 0;
    int sum_b = 0;
    for (int i = 0; i < n; i++)
    {
        sum_a += a[i];
        sum_b += b[i];
    }
    if (sum_a < sum_b)
    {
        cout << "NO";
        return 0;
    }
    if(Ford_Fulkerson(2*n+2) == sum_a)
        cout << "YES";
    else
        cout << "NO";

return 0;
}