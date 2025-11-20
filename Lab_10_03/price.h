#pragma once
#include <string>

// Структура для опису товару
struct Price {
    std::string productName;
    std::string shopName;
    double cost;
};

void InputPrices(Price* prices, int N);

void PrintPrices(const Price* prices, int N);

void SortPricesByShop(Price* prices, int N);

int FindProductByName(const Price* prices, int N, const std::string& name);

// Зчитування даних з файлу
bool LoadPricesFromFile(Price*& prices, int& N, const std::string& filename);

bool SavePricesToFile(const Price* prices, int N, const std::string& filename);
