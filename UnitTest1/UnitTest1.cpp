#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_10_03/Lab_10_03.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			// --- Тестові дані ---
			int N = 3;
			Price* prices = new Price[N];

			prices[0] = { "Apple", "StoreB", 50.0 };
			prices[1] = { "Banana", "StoreA", 30.0 };
			prices[2] = { "Orange", "StoreC", 40.0 };

			// --- Перевірка ініціалізації ---
			Assert::AreEqual(std::string("Apple"), prices[0].productName);
			Assert::AreEqual(50.0, prices[0].cost);

			// --- Тест сортування за shopName ---
			SortPricesByShop(prices, N);
			// Після сортування очікуємо порядок: StoreA, StoreB, StoreC
			Assert::AreEqual(std::string("StoreA"), prices[0].shopName);
			Assert::AreEqual(std::string("StoreB"), prices[1].shopName);
			Assert::AreEqual(std::string("StoreC"), prices[2].shopName);

			// --- Тест пошуку існуючого товару ---
			int index = FindProductByName(prices, N, "Banana");
			Assert::AreEqual(1, index);  // "Banana" знаходиться у другому елементі після сортування

			// --- Тест пошуку неіснуючого товару ---
			int notFound = FindProductByName(prices, N, "Grapes");
			Assert::AreEqual(-1, notFound);  // Товар не знайдено

			// --- Очистка динамічного масиву ---
			delete[] prices;
		}
	};
}
