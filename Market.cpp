#include "Market.h"
#include <algorithm>
using namespace std;

Market::Market() {
    Grain g; Milk m; Egg e;
    base[GRAIN] = g.baseCost();
    base[MILK] = m.baseCost();
    base[EGG] = e.baseCost();
    for (int i = 0; i < RES_COUNT; ++i) {
        history[i] = valarray<double>(0.0, HIST);
        sold[i] = 0;
    }
}

double Market::price(int r) const {
    double k = 1.0 - 0.02 * (history[r].sum() + sold[r]);
    return base[r] * max(0.3, k);
}

void Market::recordSale(int r, int n) { sold[r] += n; }

void Market::update() {
    for (int i = 0; i < RES_COUNT; ++i) {
        history[i] = history[i].cshift(1);
        history[i][HIST - 1] = sold[i];
        sold[i] = 0;
    }
}