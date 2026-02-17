#include <iostream>
#include <vector>

using namespace std;

vector<int> g[1000];
bool check[1000];
vector<pair<int, int>> cut_edges;
int d[1000];
int parent[1000];

int dfs_visit(int u, int depth){

    check[u] = true;
    d[u] = depth;
    int number_edge = 0;
    for(int v : g[u])
    {
        if(!check[v])
        {
            parent[v] = u;
            int n = dfs_visit(v, depth + 1);
            if(n == 0)
                cut_edges.push_back(make_pair(u, v));
            else
                number_edge = max(number_edge, n - 1);
        }
        else if(parent[u] != v)
        {
            int n = d[u] - d[v];
            number_edge = max(number_edge, n);
        }
    }
    return number_edge;

}

int main(){

    int n, m;
    cin >> n >> m;
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for (int i = 0; i < n; i++)
    {
        check[i] = false;
    }
    parent[0] = 0;
    for (int i = 0; i < n; i++)
    {
        if(!check[i])
            dfs_visit(i, 0);
    }
    for (auto p : cut_edges)
    {
        int u = p.first;
        int v = p.second;
        cout << u << ' ' << v << '\n';
    }
    

return 0;
}