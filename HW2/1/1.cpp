#include <iostream>

using namespace std;

int main(){
    
    int m, count = 0;
    cin >> m;

    int pack[9] = {1, 2, 5, 10, 20, 50, 100, 500, 1000};

    while (m > 0)
    {
        int i = 1;
        for ( ; i < 9; i++)
        {
            if (pack[i] > m)
            {
                break;
            }
        }
        i--;
        count += m / pack[i];
        m -= (m / pack[i]) * pack[i];
    }
    
    cout << count;

return 0;
}