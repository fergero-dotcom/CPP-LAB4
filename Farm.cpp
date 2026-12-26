#include "Farm.h"
#include <iostream>
using namespace std;

void Farm::grow() {
    int nc = cap ? cap * 2 : 4;
    Producer** n = new Producer * [nc];
    for (int i = 0; i < sz; ++i) n[i] = prod[i];
    delete[] prod;
    prod = n; cap = nc;
}

void Farm::clear() {
    for (int i = 0; i < sz; ++i) delete prod[i];
    delete[] prod;
    prod = nullptr; sz = cap = 0;
}

void Farm::copyFrom(const Farm& o) {
    sz = o.sz; cap = o.cap;
    prod = cap ? new Producer * [cap] : nullptr;
    for (int i = 0; i < sz; ++i) prod[i] = o.prod[i]->clone();
    store = o.store; market = o.market; gold = o.gold;
}

Farm::Farm(double startGold) : prod(nullptr), sz(0), cap(0), gold(startGold) {}
Farm::Farm(const Farm& o) : prod(nullptr), sz(0), cap(0), gold(0) { copyFrom(o); }
Farm& Farm::operator=(const Farm& o) {
    if (this != &o) { clear(); copyFrom(o); }
    return *this;
}
Farm::~Farm() { clear(); }

bool Farm::build(int type) {
    int cost = (type == 1) ? 200 : (type == 2) ? 400 : 300;
    if (gold < cost) { cout << "Не хватает золота!\n"; return false; }
    if (sz == cap) grow();
    if (type == 1) prod[sz++] = new WheatField();
    else if (type == 2) prod[sz++] = new CowShed();
    else prod[sz++] = new ChickenCoop();
    gold -= cost;
    return true;
}

bool Farm::buyAnimals(int index, int n) {
    if (index < 0 || index >= sz) { cout << "Нет такого объекта!\n"; return false; }
    AnimalHouse* h = dynamic_cast<AnimalHouse*>(prod[index]);
    if (!h) { cout << "Здесь нельзя держать животных!\n"; return false; }
    if (n <= 0) { cout << "Некорректное количество!\n"; return false; }
    double cost = double(h->animalPrice()) * n;
    if (gold < cost) { cout << "Не хватает золота!\n"; return false; }
    gold -= cost;
    h->addAnimals(n);
    return true;
}

bool Farm::sell(int r, int n) {
    if (r < 0 || r >= RES_COUNT) { cout << "Нет такого ресурса!\n"; return false; }
    if (n <= 0 || n > store.count(r)) {
        cout << "На складе нет столько ресурса!\n";
        return false;
    }
    gold += market.price(r) * n;
    store.take(r, n);
    market.recordSale(r, n);
    return true;
}

void Farm::feedAnimals() { for (iterator it = begin(); it != end(); ++it) (*it)->consumeFeed(store); }
void Farm::produce() { for (iterator it = begin(); it != end(); ++it) (*it)->work(store); }
void Farm::updateMarket() { market.update(); }

void Farm::printState() const {
    cout << "\n Ферма \nЗолото: " << gold << "\n";
    cout << "Склад: зерно " << store.count(GRAIN) << ", молоко " << store.count(MILK)
        << ", яйца " << store.count(EGG) << "\n";
    cout << "Цены: зерно " << market.price(GRAIN) << ", молоко " << market.price(MILK)
        << ", яйца " << market.price(EGG) << "\nОбъекты:\n";
    if (sz == 0) cout << "  (пока ничего нет)\n";
    for (int i = 0; i < sz; ++i) { cout << "  [" << i << "] "; prod[i]->print(); }
}