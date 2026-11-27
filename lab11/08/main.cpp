#include <iostream>
using namespace std;

int main() {
    int *p = new int[10];
    int *q = new int[10];
    
    for (int i = 0; i < 10; i++)
        p[i] = i;
        
    delete[] q;
    q = p;
    
    for (int i = 0; i < 10; i++)
        cout << q[i] << " ";
        
    delete[] p;
    
    return 0;
}