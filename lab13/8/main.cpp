#include <vector>
#include <iostream>
#include "package.hpp"

int main() {
    std::vector<box*> v;

    v.push_back(new box(1, 1, 1));
    v.push_back(new box(2, 2, 2));
    v.push_back(new extbox(3, 3, 3, 1));
    v.push_back(new package(10, 8, 5, 2, 100, 1.5));
    v.push_back(new box(4, 4, 4));
    v.push_back(new extbox(5, 5, 5, 1));
    v.push_back(new package(6, 6, 6, 1, 50, 1.2));

    int count_box = 0;
    int count_extbox = 0;
    int count_package = 0;

    for (box *p : v) {
        if (dynamic_cast<package*>(p)) {
            count_package++;
        } else if (dynamic_cast<extbox*>(p)) {
            count_extbox++;
        } else {
            count_box++;
        }
    }

    std::cout << "box = " << count_box << std::endl;
    std::cout << "extbox = " << count_extbox << std::endl;
    std::cout << "package = " << count_package << std::endl;

    for (box *p : v) {
        delete p;
    }
    return 0;
}