#include <iostream>
#include "box.hpp"

int main() {
    box *x = new box(10, 8, 5);
    box *y = new box(20, 5, 5);
    
    std::cout << "Before:" << std::endl;
    std::cout << "x volume = " << x->volume() << std::endl;
    std::cout << "y volume = " << y->volume() << std::endl;
    std::cout << "x address = " << x << std::endl;
    std::cout << "y address = " << y << std::endl;
    
    x = y;
    
    std::cout << "\nAfter x = y:" << std::endl;
    std::cout << "x volume = " << x->volume() << std::endl;
    std::cout << "y volume = " << y->volume() << std::endl;
    std::cout << "x address = " << x << std::endl;
    std::cout << "y address = " << y << std::endl;
    
    box *x2 = new box(10, 8, 5);
    box *y2 = new box(20, 5, 5);
    
    std::cout << "\nBefore *x2 = *y2:" << std::endl;
    std::cout << "x2 volume = " << x2->volume() << std::endl;
    std::cout << "y2 volume = " << y2->volume() << std::endl;
    std::cout << "x2 address = " << x2 << std::endl;
    std::cout << "y2 address = " << y2 << std::endl;
    
    *x2 = *y2;
    
    std::cout << "\nAfter *x2 = *y2:" << std::endl;
    std::cout << "x2 volume = " << x2->volume() << std::endl;
    std::cout << "y2 volume = " << y2->volume() << std::endl;
    std::cout << "x2 address = " << x2 << std::endl;
    std::cout << "y2 address = " << y2 << std::endl;
    
    delete x2;
    delete y2;
    delete y;
    
    return 0;
}