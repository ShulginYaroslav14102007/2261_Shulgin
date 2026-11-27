#include <iostream>
using namespace std;

int foo() {
    int *x = new int[100010000];
    return x[100010000 - 1]; 
}

int main() {
    cout << foo() << endl;
    return 0;
}