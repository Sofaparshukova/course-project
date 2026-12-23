#include "src/kitchen_manager.hpp"
#include "src/base_product.hpp"
#include "src/dairy_product.hpp"
#include "src/meat_product.hpp"
#include "src/kefir_product.hpp"
#include "src/flour_product.hpp"
#include "src/coffee_product.hpp"
#include <iostream>
#include <memory>
#include <vector>
#include <windows.h>

using namespace kitchen;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    KitchenManager manager;

    auto milk = std::make_unique<DairyProduct>("Молоко", 2.0, "3.2%");
    milk->SetExpiryDays(5);
    manager.FridgeRef().Add(std::move(milk));

    auto beef = std::make_unique<MeatProduct>("Говядина", 1.5, "Россия");
    beef->SetExpiryDays(3);
    manager.FridgeRef().Add(std::move(beef));

    auto kefir = std::make_unique<KefirProduct>("Кефир", 1.0);
    kefir->SetExpiryDays(7);
    manager.FridgeRef().Add(std::move(kefir));

    auto flour = std::make_unique<FlourProduct>("Мука", 1.0);
    manager.CabinetRef().Add(std::move(flour));

    auto coffee = std::make_unique<CoffeeProduct>("Кофе", 0.5);
    manager.CabinetRef().Add(std::move(coffee));

    manager.AddRecipe(std::make_unique<Recipe>("Блины",
        std::vector<std::pair<std::string, double>>{{"Молоко", 0.5}, {"Мука", 0.3}}, 20, "Духовка"));
    manager.AddRecipe(std::make_unique<Recipe>("Кофе",
        std::vector<std::pair<std::string, double>>{{"Кофе", 0.02}}, 5, "Кофеварка"));

    manager.AddUser(User("Иванов", Role::eGuest));
    manager.AddUser(User("Петров", Role::eChef));
    manager.AddUser(User("Сидоров", Role::eStaff));

    int choice = 0;
    while (true) {
        std::cout << "\n===== УМНАЯ КУХНЯ =====\n";
        std::cout << "1. Показать холодильник\n";
        std::cout << "2. Проверить сроки годности\n";
        std::cout << "3. Добавить продукт\n";
        std::cout << "4. Показать рецепты\n";
        std::cout << "5. Приготовить блюдо\n";
        std::cout << "6. Показать технику\n";
        std::cout << "7. Показать пользователей\n";
        std::cout << "8. Создать пользователя\n";
        std::cout << "9. Показать список покупок\n";
        std::cout << "10. Показать шкаф\n";
        std::cout << "11. Выход\n";
        std::cout << "Выбор: ";
        std::cin >> choice;

        switch (choice) {
            case 1: manager.PrintFridge(); break;
            case 2: manager.CheckExpiry(); break;
            case 3: {
                std::cout << "Тип (1-молочный, 2-мясной, 3-кефир, 4-мука, 5-кофе): ";
                int type; std::cin >> type;
                std::string name; double qty; int expiry;
                std::cout << "Название: "; std::cin >> name;
                std::cout << "Количество: "; std::cin >> qty;
                std::cout << "Срок (дней): "; std::cin >> expiry;
                if (type == 1) {
                    std::string fat; std::cout << "Жирность: "; std::cin >> fat;
                    auto p = std::make_unique<DairyProduct>(name, qty, fat);
                    p->SetExpiryDays(expiry);
                    manager.FridgeRef().Add(std::move(p));
                } else if (type == 2) {
                    std::string origin; std::cout << "Происхождение: "; std::cin >> origin;
                    auto p = std::make_unique<MeatProduct>(name, qty, origin);
                    p->SetExpiryDays(expiry);
                    manager.FridgeRef().Add(std::move(p));
                } else if (type == 3) {
                    auto p = std::make_unique<KefirProduct>(name, qty);
                    p->SetExpiryDays(expiry);
                    manager.FridgeRef().Add(std::move(p));
                } else if (type == 4) {
                    auto p = std::make_unique<FlourProduct>(name, qty);
                    manager.CabinetRef().Add(std::move(p));
                } else {
                    auto p = std::make_unique<CoffeeProduct>(name, qty);
                    manager.CabinetRef().Add(std::move(p));
                }
                break;
            }
            case 4: manager.PrintRecipes(); break;
            case 5: {
                std::cout << "Пользователь: "; std::string user; std::cin >> user;
                std::cout << "Рецепт: "; std::string recipe; std::cin >> recipe;
                std::cout << "Техника (0-духовка, 1-кофеварка): "; int dev; std::cin >> dev;
                manager.CookDish(user, recipe, dev);
                break;
            }
            case 6: manager.PrintDevices(); break;
            case 7: manager.PrintUsers(); break;
            case 8: {
                std::cout << "Имя: "; std::string name; std::cin >> name;
                std::cout << "Роль (1-гость, 2-повар, 3-сотрудник, 4-кладовщик): ";
                int r; std::cin >> r;
                Role role = Role::eGuest;
                if (r == 2) role = Role::eChef;
                else if (r == 3) role = Role::eStaff;
                else if (r == 4) role = Role::eStorekeeper;
                manager.AddUser(User(name, role));
                break;
            }
            case 9: manager.PrintShopping(); break;
            case 10: manager.PrintCabinet(); break;
            case 11: return 0;
            default: std::cout << "  Неверный выбор\n";
        }
    }
}