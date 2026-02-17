#include <iostream>
#include <vector>
#include <queue>

using namespace std;

vector<int> g [100000];
bool check[100000];

int main(){

    int n, m;
    cin >> n >> m;
    int s, t;
    cin >> s >> t;
    s--;
    t--;
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        u--;
        v--;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int path = 0;
    int number_nod = 1;
    queue<int> q;
    q.push(s);
    while (q.size() != 0)
    {
        for (int j = 0; j < number_nod; j++)
        {
            int u = q.front();
            q.pop();
            for (int v : g[u])
            {
                if (!check[v])
                {
                    if (v == t)
                    {
                        cout << path + 1;
                        return 0;
                    }
                    else
                    {
                        check[v] = true;
                        q.push(v);
                    }

                }
            }
        }
        number_nod = q.size();
        path++;
    }
    cout << -1;

return 0;
}