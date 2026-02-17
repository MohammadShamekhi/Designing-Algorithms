#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

bool compare(const vector<int>& row1, const vector<int>& row2) {
    return row1[2] < row2[2];
}

int main(){

    int n;
    cin >> n;
    vector<vector<int>> tasks(n, vector<int>(3));
    for (int i = 0; i < n; i++)
    {
        cin >> tasks[i][0] >> tasks[i][1];
        tasks[i][2] = tasks[i][1] - tasks[i][0];
    }

    sort(tasks.begin(), tasks.end(), compare);
    
    int ans = 0;
    int now_energy = 0;
    for (int i = n - 1; i >= 0; i--)
    {
        int energy = max(tasks[i][0], tasks[i][1]);
        if (now_energy - energy < 0)
        {
            ans += (energy - now_energy);
            now_energy = energy;
        }
        now_energy -= tasks[i][0];
    }

    cout << ans;
    

return 0;
}