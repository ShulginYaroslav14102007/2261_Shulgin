#include <vector>
#include <algorithm>
#include "extbox.hpp"

bool cmp(box *a, box *b) {
    return a->volume() < b->volume();
}

int main() {
    std::vector<box*> v;

    v.push_back(new box(2, 2, 2));
    v.push_back(new extbox(10, 8, 5, 2));
    v.push_back(new box(3, 3, 3));
    v.push_back(new extbox(6, 6, 6, 1));
    v.push_back(new box(4, 4, 4));
    v.push_back(new extbox(5, 5, 5, 1));
    v.push_back(new box(1, 1, 1));
    v.push_back(new extbox(8, 8, 8, 2));

    std::sort(v.begin(), v.end(), cmp);

    std::cout << "Sorted boxes:" << std::endl;
    for (box *p : v) {
        p->print();
        std::cout << "volume = " << p->volume() << std::endl;
        std::cout << "size = " << sizeof(*p) << std::endl;
        std::cout << "---" << std::endl;
    }

    for (box *p : v) {
        delete p;
    }
    return 0;
}