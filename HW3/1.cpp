#include <iostream>
#include <vector>
#include <stack>

using namespace std;

vector<int> g [100000];
bool check[100000];

bool dfs (int s, int t){

    stack<int> st;
    st.push(s);
    while (st.size() != 0)
    {
        int u = st.top();
        st.pop();
        for(int v : g[u])
            if (!check[v])
            {
                if (v == t)
                    return true;
                else
                    st.push(v);
                check[v] = true;
            }   
    }           
return false;
}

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
    if (dfs(s, t))
    {
        cout << "YES";
    }
    else
    {
        cout << "NO";
    }
    

return 0;
}