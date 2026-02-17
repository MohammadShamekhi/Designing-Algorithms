#include <iostream>

using namespace std;

int main(){

    long long int a, b;
    cin >> a >> b;
    long long int m = 1;
    while (a != 1)
    {
        if (a * m - b >= 0)
        {
            a = a * m - b;
            b = b * m;
            cout << m << ' ';
            if (b % a == 0)
            {
                b = b / a;
                a = 1;
            }
            
        }
        m ++;
    }
    cout << b;
return 0;
}