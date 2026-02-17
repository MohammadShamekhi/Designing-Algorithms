#include <iostream>
#include <vector>
#include <stack>

using namespace std;

vector<int> g[100000];
bool check[100000];
stack<int> ans;

void DFS_visit(int u){
    check[u] = true;
    for(int v : g[u])
        if (!check[v])
            DFS_visit(v);
    ans.push(u);
}

void DFS(int n){
    for (int i = 0; i < n; i++)
        if (!check[i])
            DFS_visit(i);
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
    DFS(n);
    while (ans.size() != 0)
    {
        cout << ans.top() + 1 << ' ';
        ans.pop();
    }
}