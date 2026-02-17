#include <iostream>
#include <vector>

using namespace std;

vector<pair<int, int>> adj[3000];
int d[3000];
bool s[3000];

void relax(int u, int v, int w){
    if(d[v] > d[u] + w)
        d[v] = d[u] + w;
}

int main(){
    int n, m, k;
    cin >> n >> m >> k;
    k--;
    for (int i = 0; i < m; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        u--;
        v--;
        adj[u].push_back(make_pair(v, w));
    }
    for (int i = 0; i < n; i++)
    {
        d[i] = 6001;
        s[i] = false;
    }
    d[k] = 0;
    for (int i = 0; i < n; i++)
    {
        int u = -1;
        int dis = 6001;
        for (int i = 0; i < n; i++)
        {
            if(s[i])
                continue;
            if(dis > d[i])
            {
                u = i;
                dis = d[i];
            }
        }
        if (dis == 6001)
            break;
        
        s[u] = true;
        for(auto p : adj[u])
        {
            int v = p.first;
            int w = p.second;
            relax(u, v, w);
        }
    }
    int ans = 0;
    for (int i = 0; i < n; i++)
        ans = max(ans, d[i]);
    if(ans == 6001)
        cout << -1;
    else
        cout << ans;
return 0;
}