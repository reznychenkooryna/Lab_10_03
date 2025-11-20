#include "price.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>

using namespace std;

void InputPrices(Price* prices, int N) {
    for (int i = 0; i < N; ++i) {
        cin.ignore();
        cout << "Product #" << i + 1 << endl;  // Номер продукту
        cout << "Product name: "; getline(cin, prices[i].productName);
        cout << "Shop name: "; getline(cin, prices[i].shopName);

        // Контроль помилок при введенні вартості
        do {
            cout << "Cost (UAH): "; cin >> prices[i].cost;
            if (prices[i].cost < 0)
                cout << "Error: cost cannot be negative!" << endl;
        } while (prices[i].cost < 0);
        cout << endl;
    }
}

void PrintPrices(const Price* prices, int N) {
    cout << setw(5) << "No"
        << setw(20) << "Product"
        << setw(20) << "Shop"
        << setw(10) << "Cost" << endl;
    cout << "--------------------------------------------------------" << endl;
    for (int i = 0; i < N; ++i) {
        cout << setw(5) << i + 1
            << setw(20) << prices[i].productName
            << setw(20) << prices[i].shopName
            << setw(10) << prices[i].cost << endl;
    }
}

void SortPricesByShop(Price* prices, int N) {
    sort(prices, prices + N, [](const Price& a, const Price& b) {
        return a.shopName < b.shopName;
        });
}

int FindProductByName(const Price* prices, int N, const string& name) {
    for (int i = 0; i < N; ++i) {
        if (prices[i].productName == name)
            return i;
    }
    return -1;  // Якщо товар не знайдено
}

// Функція для зчитування даних з файлу
bool LoadPricesFromFile(Price*& prices, int& N, const string& filename) {
    ifstream fin(filename);
    if (!fin.is_open()) return false;

    fin >> N;
    fin.ignore();
    prices = new Price[N];

    for (int i = 0; i < N; ++i) {
        getline(fin, prices[i].productName);
        getline(fin, prices[i].shopName);
        fin >> prices[i].cost;
        fin.ignore();
    }
    fin.close();
    return true;
}

bool SavePricesToFile(const Price* prices, int N, const string& filename) {
    ofstream fout(filename);
    if (!fout.is_open()) return false;

    fout << N << endl;
    for (int i = 0; i < N; ++i) {
        fout << prices[i].productName << endl;
        fout << prices[i].shopName << endl;
        fout << prices[i].cost << endl;
    }
    fout.close();
    return true;
}
