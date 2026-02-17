#include <iostream>
#include <queue>

using namespace std;

int g[100][100];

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
    for (int i = 0; i < m; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        u--;
        v--;
        g[u][v] += w;
    }
    cout << Ford_Fulkerson(n);

return 0;
}