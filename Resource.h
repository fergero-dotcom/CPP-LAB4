#pragma once
#include <string>

class Resource {
public:
    virtual ~Resource() {}
    virtual double baseCost() const = 0;
    virtual std::string name() const = 0;
};

class Grain : public Resource {
public:
    double baseCost() const { return 10; }
    std::string name() const { return "Зерно"; }
};

class Milk : public Resource {
public:
    double baseCost() const { return 40; }
    std::string name() const { return "Молоко"; }
};

class Egg : public Resource {
public:
    double baseCost() const { return 25; }
    std::string name() const { return "Яйца"; }
};

enum ResId { GRAIN = 0, MILK = 1, EGG = 2, RES_COUNT = 3 };