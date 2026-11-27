#include <iostream>
using namespace std;

double choose(double &a, bool flg) {
    double pi = 3.14;
    double &r = flg ? pi : a;
    return r;
}

int main() {
    double a = 2.7;
    
    const double &pi = choose(a, true);
    cout << pi << endl;
    
    const double &e = choose(a, false);
    cout << e << endl;
    
    cout << pi << endl;
    
    return 0;
}