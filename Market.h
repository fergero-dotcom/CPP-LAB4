#pragma once
#include <valarray>
#include "Resource.h"

class Market {
    static const int HIST = 3;
    std::valarray<double> history[RES_COUNT];
    double sold[RES_COUNT];
    double base[RES_COUNT];
public:
    Market();
    double price(int r) const;
    void recordSale(int r, int n);
    void update();
};