#pragma once
#include "Producer.h"
#include "Market.h"

class Farm {
public:
    typedef Producer** iterator;
private:
    Producer** prod;
    int sz, cap;
    Warehouse store;
    Market market;
    double gold;

    void grow();
    void clear();
    void copyFrom(const Farm& o);
public:
    Farm(double startGold);
    Farm(const Farm& o);
    Farm& operator=(const Farm& o);
    ~Farm();

    iterator begin() { return prod; }
    iterator end() { return prod + sz; }
    int size() const { return sz; }
    double getGold() const { return gold; }

    bool build(int type);
    bool buyAnimals(int index, int n);
    bool sell(int r, int n);
    double price(int r) const { return market.price(r); }

    void feedAnimals();
    void produce();
    void updateMarket();
    void printState() const;
};