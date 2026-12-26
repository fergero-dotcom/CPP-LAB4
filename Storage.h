#pragma once
#include "Resource.h"

template <class T>
class Storage {
    T* items;
    int sz, cap;
    void grow() {
        int nc = cap ? cap * 2 : 8;
        T* n = new T[nc];
        for (int i = 0; i < sz; ++i) n[i] = items[i];
        delete[] items;
        items = n;
        cap = nc;
    }
public:
    Storage() : items(nullptr), sz(0), cap(0) {}
    Storage(const Storage& o) : items(nullptr), sz(o.sz), cap(o.cap) {
        if (cap) {
            items = new T[cap];
            for (int i = 0; i < sz; ++i) items[i] = o.items[i];
        }
    }
    Storage& operator=(const Storage& o) {
        if (this == &o) return *this;
        T* n = o.cap ? new T[o.cap] : nullptr;
        for (int i = 0; i < o.sz; ++i) n[i] = o.items[i];
        delete[] items;
        items = n; sz = o.sz; cap = o.cap;
        return *this;
    }
    ~Storage() { delete[] items; }

    void add(const T& item) { if (sz == cap) grow(); items[sz++] = item; }
    bool take(int n) {
        if (n < 0 || n > sz) return false;
        sz -= n;
        return true;
    }
    int count() const { return sz; }
};

struct Warehouse {
    Storage<Grain> grain;
    Storage<Milk>  milk;
    Storage<Egg>   egg;

    int count(int r) const {
        if (r == GRAIN) return grain.count();
        if (r == MILK)  return milk.count();
        return egg.count();
    }
    bool take(int r, int n) {
        if (r == GRAIN) return grain.take(n);
        if (r == MILK)  return milk.take(n);
        return egg.take(n);
    }
};