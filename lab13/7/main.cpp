#include "package.hpp"

int main() {
    package p_stack(10, 8, 5, 2, 100, 1.5);
    package *p_heap = new package(10, 8, 5, 2, 100, 1.5);

    std::cout << "--- stack package ---" << std::endl;
    std::cout << "&p_stack = " << &p_stack << std::endl;
    std::cout << "size = " << sizeof(p_stack) << std::endl;
    p_stack.addr();
    std::cout << "delivery_price = " << p_stack.delivery_price() << std::endl;

    std::cout << "--- heap package ---" << std::endl;
    std::cout << "&p_heap = " << p_heap << std::endl;
    std::cout << "size = " << sizeof(*p_heap) << std::endl;
    p_heap->addr();
    std::cout << "delivery_price = " << p_heap->delivery_price() << std::endl;

    box *b = p_heap;
    extbox *e = p_heap;
    contents *c = p_heap;

    std::cout << "box* = " << b << std::endl;
    std::cout << "extbox* = " << e << std::endl;
    std::cout << "contents* = " << c << std::endl;

    delete p_heap;
    return 0;
}