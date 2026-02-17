#include <iostream>
#include <vector>
#include <stack>

using namespace std;

stack<int> f;
vector<int> g[1000000];
vector<int> gt[1000000];
bool check[1000000];

void dfs(int u){

    check[u] = true;
    for(int v : g[u])
        if(!check[v])
            dfs(v);
    f.push(u);
}

void dfs_transpose(int u){

    check[u] = true;
    for(int v : gt[u])
        if(!check[v])
            dfs_transpose(v);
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
        g[u].push_back(v);
    }

    for (int i = 0; i < n; i++)
        if(!check[i])
            dfs(i);
    
    for (int i = 0; i < n; i++)
        check[i] = false;

    for (int i = 0; i < n; i++)
        for(int v : g[i])
            gt[v].push_back(i);
    

    int ans = 0;
    while (f.size() != 0)
    {
        int u = f.top();
        f.pop();
        if (!check[u])
        {
            dfs_transpose(u);
            ans++;
        }       
    }
    
    cout << ans;

return 0;
}