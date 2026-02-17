#include <iostream>
#include <vector>

using namespace std;

vector<int> g[10000];
bool check[10000];

int dfs(int u, int* ans, int depth){
    check[u] = true;
    int d1, d2;
    d1 = depth;
    d2 = depth;
    for(int v : g[u])
    {
        if(!check[v])
        {
            int d = dfs(v, ans, depth + 1);
            if (d1 > d2)
            {
                if(d > d2)
                    d2 = d;
            }
            else
            {
                if(d > d1)
                    d1 = d; 
            } 
        }
    }
    if(d1 - depth + d2 - depth > *ans)
        *ans = d1 - depth + d2 - depth;
    return max(d1, d2);
}

int main(){

    int V;
    cin >> V;
    for (int i = 0; i < V - 1; i++)
    {
        int u, v;
        cin >> u >> v;
        u--;
        v--;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int ans = 0;
    dfs(0, &ans, 0);
    cout << ans;

return 0;
}