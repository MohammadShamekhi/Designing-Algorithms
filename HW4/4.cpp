#include <iostream>
#include <cmath>
#include <iomanip>
#include <algorithm>

using namespace std;

int Max_n = 200;
double g[200][200];
bool check[200];
double MinEdge[200];
int parent[200];
double tree_edge[200];

double prim(int n){
    double MST = 0;
    for (int i = 0; i < n; i++)
    {
        MinEdge[i] = 9000;
    }
    MinEdge[0] = 0;
    parent[0] = 0;
    for (int i = 0; i < n; i++)
    {
        int u = -1;
        double cost = 9000;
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
                if(MinEdge[v] > g[v][u])
                {
                    MinEdge[v] = g[v][u];
                    parent[v] = u;
                }
        MST += cost;
        if(i != 0)
            tree_edge[i - 1] = cost;
    }
    return MST;
}

int main(){

    int n;
    cin >> n;
    int coordinates[Max_n][2];
    for (int i = 0; i < n; i++)
    {
        int x, y;
        cin >> x >> y;
        coordinates[i][0] = x;
        coordinates[i][1] = y;
    }
    int k;
    cin >> k;
    for (int i = 0; i < n; i++)
    {
        g[i][i] = 9000;
        for (int j = i + 1; j < n; j++)
        {
            int d1 = (coordinates[i][0] - coordinates[j][0]) * (coordinates[i][0] - coordinates[j][0]);
            int d2 = (coordinates[i][1] - coordinates[j][1]) * (coordinates[i][1] - coordinates[j][1]);
            double d = sqrt(d1 + d2);
            g[i][j] = d;
            g[j][i] = d;
        }
    }
    
    double mst = prim(n);
    sort(tree_edge, tree_edge + n - 1);
    tree_edge[n - 1] = 0;
    cout << fixed << setprecision(8) << tree_edge[n-k];

return 0;
}