#include "src/base_product.hpp"
#include "src/dairy_product.hpp"
#include "src/meat_product.hpp"
#include "src/kefir_product.hpp"
#include "src/rubles.hpp"
#include "src/money_utils.hpp"
#include "src/kitchen_catalog.hpp"

#include <iostream>
#include <memory>
#include <vector>
#include <windows.h>

using namespace kitchen;
// Поиск продукта по имени
BaseProduct* FindProduct(std::vector<std::unique_ptr<BaseProduct>>& products, std::string_view name) {
    for (auto& p : products) {
        if (p->GetName() == name) return p.get();
    }
    return nullptr;
}

// Поиск продукта по ID
BaseProduct* FindProduct(std::vector<std::unique_ptr<BaseProduct>>& products, int id) {
    for (auto& p : products) {
        if (p->GetId() == id) return p.get();
    }
    return nullptr;
}
// Дружественный оператор 
std::ostream& operator<<(std::ostream& out, const BaseProduct& product) {
    return out << product.Describe(); 
}


int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::cout << "ЛАБА 6. Часть 1 - Статический полиморфизм\n\n";

    // 1. Раннее и позднее связывание
    std::cout << "1. Перегрузка функций (поиск)\n";
    auto milk = std::make_unique<DairyProduct>("Молоко", 2.0, "3.2%");
    auto beef = std::make_unique<MeatProduct>("Говядина", 1.5, "Россия");
    auto yogurt = std::make_unique<DairyProduct>("Йогурт", 1.0, "2.5%");

    std::vector<std::unique_ptr<BaseProduct>> products;
    products.push_back(std::move(milk));
    products.push_back(std::move(beef));
    products.push_back(std::move(yogurt));

    std::cout << "  Поиск по имени 'Говядина': " << FindProduct(products, "Говядина")->GetName() << "\n";
    std::cout << "  Поиск по ID 2: " << FindProduct(products, 2)->GetName() << "\n";

    // 2. Перегрузка операторов
    std::cout << "\n2. Перегрузка операторов\n";
    Rubles fine{ 10 };       // 10 руб.
    Rubles deposit{ 250, 50 }; // 250 руб. 50 коп.
    Rubles total = fine * 12 + deposit;
    total += Rubles{ 0, 99 };

    std::cout << "  Итог: " << total << "\n";
    std::cout << std::boolalpha;
    std::cout << "  fine < deposit: " << (fine < deposit) << "\n";
    std::cout << "  fine == Rubles{10}: " << (fine == Rubles{ 10, 0 }) << "\n";

    // 3. Дружественный оператор вывода
    std::cout << "\n3. Вывод иерархии через <<\n";
    for (const auto& p : products) {
        std::cout << "  " << *p << "\n";
    }

    // 4. Шаблонная функция с концептом
    std::cout << "\n4. Шаблонная функция Percent\n";
    std::cout << "  Percent(3, 12) = " << Percent(3, 12) << "%\n";
    std::cout << "  Percent(1.5, 6.0) = " << Percent(1.5, 6.0) << "%\n";

    // 5.  Шаблонный класс с концептом
    KitchenCatalog<DairyProduct> dairyCatalog{ "Молочный отдел" };
    dairyCatalog.Add(std::make_unique<DairyProduct>("Сыр", 0.5, "45%"));
    dairyCatalog.Add(std::make_unique<DairyProduct>("Кефир", 1.0, "1%"));

    std::cout << "  В каталоге (DairyProduct): " << dairyCatalog.Size() << " шт.\n";
    std::cout << "  Первый элемент: " << dairyCatalog[0].Describe() << "\n";

    KitchenCatalog<BaseProduct> generalCatalog{ "Общий склад" };
    generalCatalog.TakeAll(dairyCatalog); // Перемещаем всё из dairy в general
    std::cout << "  После переноса: в общем " << generalCatalog.Size() << ", в молочном " << dairyCatalog.Size() << "\n";

    std::cout << "\nПрограмма завершена\n";
    return 0;
}