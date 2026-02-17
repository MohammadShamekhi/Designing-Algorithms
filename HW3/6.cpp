#include <iostream>
#include <vector>
#include <queue>

using namespace std;

vector<int> row[401];
vector<int> col[401];
bool check[401];
bool finish[401];
int ans[400][400];
bool is_correct = true;

void dfs(int u, vector<int> g[], int* f, int* time){
    check[u] = true;
    for(int i = 0; i < g[u].size(); i++)
    {
    	int v = g[u][i];
        if(!check[v])
            dfs(v, g, f, time);
        else
            if(!finish[v])
            {
                is_correct = false;
                return;
            }
    }
    finish[u] = true;
    f[u] = *time;
    *time = *time - 1;
}

int main(){

    int n, m, k;
    cin >> k >> n >> m;
    for (int i = 0; i < n; i++)
    {
        int u, v;
        cin >> u >> v;
        row[u].push_back(v);
    }
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        col[u].push_back(v);
    }
    int f1[401];
    int temp = 0;
    int* time = &temp;
    *time = k - 1;
    for (int i = 1; i <= k; i++)
        if (!check[i])
            dfs(i, row, f1, time);
    if(!is_correct)
    {
        cout << -1;
        return 0;
    }
    for (int i = 1; i <= k; i++)
        check[i] = false;
    int f2[401];
    *time = k - 1;
    for (int i = 1; i <= k; i++)
        if (!check[i])
            dfs(i, col, f2, time);
    if (!is_correct)
    {
        cout << -1;
        return 0;
    }
    for (int i = 1; i <= k; i++)
        ans[f1[i]][f2[i]] = i;
    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < k; j++)
        {
            cout << ans[i][j] << ' ';
        }
        cout << endl;
    }
    
return 0;
}
