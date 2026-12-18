#pragma once
#include "extbox.hpp"
#include "contents.hpp"

class package : public extbox, public contents {
public:
    package(double len, double wid, double hei, double thick,
            double p, double f) :
        extbox(len, wid, hei, thick), contents(p, f) {
    }
    double delivery_price();
    void addr();
};

double package::delivery_price() {
    return contents::delivery_price() + volume() * 0.1;
}

void package::addr() {
    extbox::addr();
    contents::addr();
}