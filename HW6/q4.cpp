#include <iostream>
#include <queue>

using namespace std;

int g[5000][5000];

bool bfs(int n, int parent[], int s, int t){

    queue<int> q;
    bool check[n];
    for (int i = 0; i < n; i++)
        check[i] = false;
    q.push(s);
    check[s] = true;
    parent[s] = s;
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
        if(check[t])
            break;    
    }
    return check[t];
}

int Ford_Fulkerson(int n, int s, int t){

    int parent[n];
    int f = 0;
    while (bfs(n, parent, s, t))
    {
        int v = t;
        int e_min = 100000;
        while (v != s)
        {
            e_min = min(e_min, g[parent[v]][v]);
            v = parent[v];
        }
        v = t;
        while (v != s)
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
    int s, t;
    cin >> s >> t;
    for (int i = 0; i < m; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        g[u][v] += w;
    }
    cout << Ford_Fulkerson(n, s, t);

return 0;
}