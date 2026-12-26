#pragma once
#include <string>
#include "Storage.h"

class Producer {
public:
    static int alive;
    Producer() { ++alive; }
    Producer(const Producer&) { ++alive; }
    virtual ~Producer() { --alive; }

    virtual void consumeFeed(Warehouse&) {}
    virtual void work(Warehouse& w) = 0;
    virtual void print() const = 0;
    virtual Producer* clone() const = 0;
};

class WheatField : public Producer {
public:
    void work(Warehouse& w);
    void print() const;
    Producer* clone() const { return new WheatField(*this); }
};

class AnimalHouse : public Producer {
protected:
    int animals;
    int fed;
    int feedNorm;
public:
    AnimalHouse(int norm) : animals(0), fed(0), feedNorm(norm) {}
    void addAnimals(int n) { animals += n; }
    virtual int animalPrice() const = 0;
    virtual std::string animalName() const = 0;
    void consumeFeed(Warehouse& w);
};

class CowShed : public AnimalHouse {
public:
    CowShed() : AnimalHouse(2) {}
    int animalPrice() const { return 150; }
    std::string animalName() const { return "коров"; }
    void work(Warehouse& w);
    void print() const;
    Producer* clone() const { return new CowShed(*this); }
};

class ChickenCoop : public AnimalHouse {
public:
    ChickenCoop() : AnimalHouse(1) {}
    int animalPrice() const { return 50; }
    std::string animalName() const { return "кур"; }
    void work(Warehouse& w);
    void print() const;
    Producer* clone() const { return new ChickenCoop(*this); }
};