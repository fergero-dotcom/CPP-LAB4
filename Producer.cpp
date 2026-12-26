#include "Producer.h"
#include <iostream>
#include <algorithm>
using namespace std;

int Producer::alive = 0;

void WheatField::work(Warehouse& w) {
    for (int i = 0; i < 5; ++i) w.grain.add(Grain());
}
void WheatField::print() const {
    cout << "Пшеничное поле (5 зерна/ход)\n";
}

void AnimalHouse::consumeFeed(Warehouse& w) {
    int canFeed = w.grain.count() / feedNorm;
    fed = min(animals, canFeed);
    w.grain.take(fed * feedNorm);
}

void CowShed::work(Warehouse& w) {
    for (int i = 0; i < fed * 2; ++i) w.milk.add(Milk());
}
void CowShed::print() const {
    cout << "Коровник: коров " << animals << ", накормлено в этот ход " << fed << "\n";
}

void ChickenCoop::work(Warehouse& w) {
    for (int i = 0; i < fed; ++i) w.egg.add(Egg());
}
void ChickenCoop::print() const {
    cout << "Курятник: кур " << animals << ", накормлено в этот ход " << fed << "\n";
}