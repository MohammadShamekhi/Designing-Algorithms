#include <iostream>
#include <set>
#include <vector>

using namespace std;

const int MAXN = 1e6;
const int MAXM = 1e8;
long long int d[MAXN];
bool check[MAXN];
int disappear[MAXN];
vector<pair<int, int>> g[MAXN];


int main(){

    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; i++)
    {
        int dis;
        cin >> dis;
        disappear[i] = dis;
    }
    for (int i = 0; i < m; i++)
    {
        int u, v, e;
        cin >> u >> v >> e;
        g[u].push_back({v, e});
        g[v].push_back({u, e});
    }
    for (int i = 0; i < n; i++)
    {
        d[i] = 6000000000;
    }
    set<pair<long long int, int>> s;
    s.insert({0, 0});
    while (!s.empty())
    {
        long long int cost = (*s.begin()).first;
        int u = (*s.begin()).second;
        check[u] = true;
        s.erase({cost, u});
        if(cost >= disappear[u])
            d[u] = -1;
        else
        {
            d[u] = cost;
            for(auto p : g[u])
            {
                int v = p.first;
                int e = p.second;
                if(d[u] + e < d[v])
                {
                    s.erase({d[v], v});
                    d[v] = d[u] + e;
                    s.insert({d[u] + e, v});
                }
            }
        }
    }
    for (int i = 0; i < n; i++)
    {
        if (!check[i])
        {
            cout << -1 << ' ';
            continue;
        }
        
        cout << d[i] << ' ';
    }
    
    
return 0;
}