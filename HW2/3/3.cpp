#include <iostream>

using namespace std;

int main(){

    long long int x, n;
    cin >> x >> n;
    

    int number[n][2];
    for (int i = 0; i < n; i++)
    {
        cin >> number[i][0];
        number[i][1] = 0;
    }

    if (n == 0)
    {
        cout << 0;
        return 0;
    }

    int t = 0;
    int max = -1;
    int index = -1;
    while (true)
    {
        int m = -1;
        for (int i = 0; i < n; i++)
        {
            if (m < number[i][0])
            {
                m = number[i][0];
            }
            if (number[i][0] > max && t >= number[i][1])
            {
                max = number[i][0];
                index = i;
            }
            
        }
         if (m == 0)
         {
            break;
         }
         if (max != -1)
         {
            number[index][0] --;
            number[index][1] =  t + x + 1;
         }
         max = -1;
         t++;
    }

    cout << t;

return 0;
}