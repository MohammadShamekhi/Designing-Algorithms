#include <iostream>
#include <vector>
#include <cstring>

using namespace std;

bool g[1000][1000];
bool check[1000];
int MinEdge[1000];

int prim(int n){
    int MST = 0;
    for (int i = 0; i < n; i++)
    {
        MinEdge[i] = 1;
    }
    MinEdge[0] = 0;
    for (int i = 0; i < n; i++)
    {
        int u = -1;
        int cost = 10;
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
            if (!g[u][v])
                MinEdge[v] = 0;
        MST += cost;
    }
    return MST;
}

int main(){

    int n, m;
    cin >> n >> m;
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        u--;
        v--;
        g[u][v] = true;
        g[v][u] = true;
    }
    int mst = prim(n);
    cout << m - mst;
return 0;
}