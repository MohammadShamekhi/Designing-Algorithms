#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int g[100][100];
vector<pair<int,int>> tree[100];
bool edge_tree[100][100];
bool critical_edge[100][100];
int turn[100][100];
int more_one[100][100];

void Prim(int n){
    int MinEdge[100];
    bool check[100];
    int parent[100];
    for (int i = 0; i < n; i++)
    {
        MinEdge[i] = 1000000;
        check[i] = false;
        parent[i] = -1;
    }
    MinEdge[0] = 0;
    parent[0] = 0;
    for (int i = 0; i < n; i++)
    {
        int u = -1;
        int cost = 1000000;
        for (int j = 0; j < n; j++)
        {
            if(MinEdge[j] < cost && !check[j])
            {
                u = j;
                cost = MinEdge[j];
            }
        }
        check[u] = true;
        for (int v = 0; v < n; v++)
            if(!check[v])
                if(MinEdge[v] > g[v][u] && g[v][u] != 0)
                {
                    MinEdge[v] = g[v][u];
                    parent[v] = u;
                }
    }
    for (int i = 0; i < n; i++)
    {
        if(parent[i] != i)
        {
            tree[i].push_back(make_pair(parent[i], g[i][parent[i]]));
            tree[parent[i]].push_back(make_pair(i, g[i][parent[i]]));
            edge_tree[i][parent[i]] = 1;
            edge_tree[parent[i]][i] = 1;
        }
    }
}


bool dfs(int u, int v, int cost, int parent, bool* exist){
    if (u == v)
    {
        return true;
    }
    else
    {
        for(auto p : tree[u])
        {
            int k = p.first;
            int c = p.second;
            if(k == parent)
                continue;
            if(dfs(k, v, cost, u, exist))
            {
                if(c == cost)
                {
                    critical_edge[u][k] = false;
                    critical_edge[k][u] = false;
                    *exist = true;
                }
                return true;
            }
        }
        return false;
    }
}

int main(){

    int n, m;
    cin >> n >> m;
    int M[m][2];
    for (int i = 0; i < m; i++)
    {
        int u, v, c;
        cin >> u >> v >> c;
        M[i][0] = u;
        M[i][1] = v;
        g[u][v] = c;
        g[v][u] = c;
        turn[u][v] = i;
        turn[v][u] = i;
        more_one[min(u, v)][max(u, v)]++;
    }
    Prim(n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            critical_edge[i][j] = true;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
        {
            if(edge_tree[i][j])
            {
                if(more_one[i][j] > 1)
                    {
                        critical_edge[i][j] = false;
                        critical_edge[j][i] = false;
                    }
            }
            if(g[i][j] != 0 && !edge_tree[i][j])
            {
                bool exist = false;
                dfs(i, j, g[i][j], i, &exist);
                if(exist)
                {
                    critical_edge[i][j] = false;
                    critical_edge[j][i] = false;
                }   
            }
        }
    int cnt = 0;
    int crit[200];
    for (int i = 0; i < m; i++)
    {
         if(critical_edge[M[i][0]][M[i][1]] && edge_tree[M[i][0]][M[i][1]])
          {
            crit[cnt] = i;
            cnt++;
          }
    }
    if (!cnt)
    {
        cout << -1;
    }
    else
    {
        for (int i = 0; i < cnt; i++)
        {
            cout << crit[i] << " ";
        }
        
    }
    cout << endl;
    cnt = 0;
    for (int i = 0; i < m; i++)
    {
            if(!critical_edge[M[i][0]][M[i][1]])
            {
                crit[cnt] = i;
                cnt++;
            }
    }
    if (!cnt)
    {
        cout << -1;
    }
    else
    {
        for (int i = 0; i < cnt; i++)
        {
            cout << crit[i] << " ";
        }
    }
    cout << endl;
return 0;
}