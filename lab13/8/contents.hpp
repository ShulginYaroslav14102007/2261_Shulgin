#pragma once
#include <iostream>

class contents {
protected:
    double price;
    double fragility;
public:
    contents(double p, double f) : price(p), fragility(f) {}
    virtual double delivery_price();
    virtual void addr();
    virtual ~contents() {}
};

double contents::delivery_price() {
    return price * fragility;
}

void contents::addr() {
    std::cout << "&price = " << &price << std::endl;
    std::cout << "&fragility = " << &fragility << std::endl;
}