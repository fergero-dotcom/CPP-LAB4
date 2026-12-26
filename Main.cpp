#include <iostream>
#include "Farm.h"
#include <windows.h> 
using namespace std;

int readInt() {
    int x;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Введите число: ";
    }
    return x;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    const double GOAL = 10000;
    const int MAX_TURNS = 20;

    Farm farm(500);
    int turn = 1;
    bool quit = false;

    while (turn <= MAX_TURNS && !quit) {
        cout << "\n Ход " << turn << " из " << MAX_TURNS << " \n";
        farm.feedAnimals();
        farm.produce();
        farm.updateMarket();
        bool endTurn = false;
        while (!endTurn) {
            farm.printState();
            cout << "\n1) Построить объект\n2) Купить животных\n3) Продать ресурсы\n"
                "4) Посмотреть состояние\n5) Пропустить ход\n6) Завершить игру\n> ";
            int c = readInt();
            if (c == 1) {
                cout << "1 - поле (200), 2 - коровник (400), 3 - курятник (300): ";
                int t = readInt();
                if (t >= 1 && t <= 3) farm.build(t);
                else cout << "Неверный выбор!\n";
            }
            else if (c == 2) {
                cout << "Номер объекта: ";
                int i = readInt();
                cout << "Сколько животных: ";
                int n = readInt();
                farm.buyAnimals(i, n);
            }
            else if (c == 3) {
                cout << "Что продать (0 - зерно, 1 - молоко, 2 - яйца): ";
                int r = readInt();
                cout << "Сколько: ";
                int n = readInt();
                farm.sell(r, n);
            }
            else if (c == 4) {
            }
            else if (c == 5) {
                endTurn = true;
            }
            else if (c == 6) {
                endTurn = true; quit = true;
            }
            else {
                cout << "Неверный пункт меню!\n";
            }
        }
        if (farm.getGold() >= GOAL) break;
        ++turn;
    }

    cout << "\n ИТОГ \nЗолото: " << farm.getGold() << " из " << GOAL << "\n";
    cout << (farm.getGold() >= GOAL ? "ПОБЕДА!\n" : "ПОРАЖЕНИЕ: цель не достигнута.\n");
    return 0;
}