#include <iostream>
#include "rational.hpp"
using namespace std;

int main() {
    rational r1;
    rational r2 = 3;
    rational r3(-2, 3);
    rational r4 = r3;

    cout << "Object size = " << sizeof(rational) << endl;

    return 0;
}