#include <iostream>
#include "price.h"

using namespace std;

int main() {
    Price* prices = nullptr;  // Динамічний масив товарів
    int N = 0;                // Кількість товарів

    int menu;
    do {
        cout << "Menu:"  << endl;
        cout << "[1] Input products from keyboard" << endl;
        cout << "[2] Display products" << endl;
        cout << "[3] Sort products by shop name" << endl;
        cout << "[4] Search product by name" << endl;
        cout << "[5] Load products from file" << endl;
        cout << "[6] Save products to file" << endl;
        cout << "[0] Exit" << endl;
        cout << "Choose an option: ";
        cin >> menu;

        switch (menu) {
        case 1:
            cout << "Enter number of products: ";
            cin >> N;
            delete[] prices;
            prices = new Price[N];
            InputPrices(prices, N);
            break;
        case 2:
            if (prices) PrintPrices(prices, N);
            else cout << "Array is empty!" << endl;
            break;
        case 3:
            if (prices) SortPricesByShop(prices, N);
            else cout << "Array is empty!" << endl;
            break;
        case 4:
            if (prices) {
                cin.ignore();
                string name;
                cout << "Enter product name to search: ";
                getline(cin, name);
                int index = FindProductByName(prices, N, name);
                if (index != -1) {
                    cout << "Product found:" << endl;
                    cout << prices[index].productName << " | "
                        << prices[index].shopName << " | "
                        << prices[index].cost << " UAH" << endl;
                }
                else {
                    cout << "Product not found." << endl;
                }
            }
            else cout << "Array is empty!" << endl;
            break;
        case 5: {
            cin.ignore();
            string filename;
            cout << "Enter filename to load: ";
            getline(cin, filename);
            if (LoadPricesFromFile(prices, N, filename))
                cout << "Data loaded successfully." << endl;
            else
                cout << "Error opening file!" << endl;
            break;
        }
        case 6: {
            if (prices) {
                cin.ignore();
                string filename;
                cout << "Enter filename to save: ";
                getline(cin, filename);
                if (SavePricesToFile(prices, N, filename))
                    cout << "Data saved successfully." << endl;
                else
                    cout << "Error opening file!" << endl;
            }
            else {
                cout << "Array is empty!" << endl;
            }
            break;
        }
        case 0: break;
        default: cout << "Invalid option!" << endl; break;
        }

    } while (menu != 0);

    delete[] prices;
    return 0;
}
