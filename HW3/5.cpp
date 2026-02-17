#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int V, E;

int min_virus_spreading_time (vector<int> adjacency_list [], int initial_infected){
    
    int ans = -1;
    queue<int> q;
    q.push(initial_infected);
    bool check[V];
    check[initial_infected] = true;
    while (q.size() != 0)
    {
        int size = q.size();
        for (int i = 0; i < size; i++)
        {
            int u = q.front();
            q.pop();
            for(int v : adjacency_list[u])
                if (!check[v])
                {
                    q.push(v);
                    check[v] = true;
                }
        }
        ans++;
    }
    return ans;
}

int main(){

    int initial_infected;
    cin >> initial_infected;
    cin >> V >> E;
    vector<int> g[V]; 
    for (int i = 0; i < E; i++)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int ans =  min_virus_spreading_time(g, initial_infected);
    cout << ans;

return 0;
}