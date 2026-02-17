#include <iostream>
#include <algorithm>

using namespace std;

int wells[10000];
pair<int, pair<int, int>> pipes[10000];
int parent[10000], depth[10000], cost_set[10000], minimum_set[10000];  // for DSU

int find(int u){
    int p = parent[u];
    if (p == u)
        return p;
    else
        return find(p);
}

void merge(int u, int v, int e){
    u = find(u);
    v = find(v);
    if (u == v)
        return;
    if (depth[u] < depth[v])
        swap(u, v);
    int new_cost = cost_set[u] + cost_set[v] + e - max(minimum_set[u], minimum_set[v]);
    if (new_cost < cost_set[u] + cost_set[v])
    {
        cost_set[u] = new_cost;
        minimum_set[u] = min(minimum_set[u], minimum_set[v]);
        parent[v] = u;
        depth[u] = max(depth[u], depth[v] + 1);
    }
}

int main(){

    int n, m;
    cin >> n >> m;

    for (int i = 0; i < n; i++)
    {
        int cost;
        cin >> cost;
        wells[i] = cost;
    }

    for (int i = 0; i < m; i++)
    {
        int u, v, cost;
        cin >> u >> v >> cost;
        u--;
        v--;
        pipes[i].first = cost;
        pipes[i].second.first = u;
        pipes[i].second.second = v;
    }

    for (int i = 0; i < n; i++)
    {
        parent[i] = i;
        depth[i] = 0;
        cost_set[i] = wells[i];
        minimum_set[i] = wells[i];
    }
    
    sort(pipes, pipes + m);

    for (int i = 0; i < m; i++)
    {
        int u = pipes[i].second.first;
        int v = pipes[i].second.second;
        int e = pipes[i].first;
        merge(u, v ,e);
    }
    
    int ans = 0;
    for (int i = 0; i < n; i++)
    {
        if(parent[i] == i)
            ans += cost_set[i];
    }
    
    cout << ans;
    
return 0;
}