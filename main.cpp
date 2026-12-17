#include "src/loan.hpp"
#include "src/payment_variant.hpp"
#include "src/kitchen_manager.hpp"
#include <iostream>
#include <vector>
#include <variant>
#include <windows.h>

using namespace kitchen;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::cout << "ЛАБА 7. Часть 1 - Контейнеры, алгоритмы, лямбды\n\n";

     KitchenManager manager;
    manager.AddLoan({ "Иванов", "Молоко", 0, true });
    manager.AddLoan({ "Петров", "Кефир", 12, false });
    manager.AddLoan({ "Сидорова", "Сыр", 40, false });
    manager.AddLoan({ "Козлов", "Мясо", 2, false });

     // 1. Сортировка
    std::cout << "1. Сортировка по просрочке:\n";
    manager.SortByOverdue();
    for (const auto& loan : manager.Loans()) {
        std::cout << "  " << loan << "\n";
    }

    // 2.  Поиск (find_if)
   std::cout << "\n2. Первая просрочка:\n";
    if (auto* loan = manager.FindFirstOverdue()) {
        std::cout << "  " << *loan << "\n";
    }


    // 3. Копирование (copy_if)
    std::cout << "\n3. Все невозвращённые просрочки:\n";
    for (const auto& loan : manager.GetOverdueLoans()) {
        std::cout << "  " << loan << "\n";
    }

    // 4. Преобразование (transform)
   std::cout << "\n4. Штрафы по выдачам:\n";
    auto fines = manager.GetAllFines();
    std::cout << "  Общая сумма штрафов: " << KitchenManager::TotalFines(fines) << "\n";

    // 5.  any_of
    std::cout << "\n5. Есть ли должник > 30 дней? "
              << (manager.HasBigDebtor() ? "Да" : "Нет") << "\n";

    // 6. max_element
    std::cout << "\n6. Худшая просрочка:\n";
    if (auto* worst = manager.GetWorstLoan()) {
        std::cout << "  " << *worst << "\n";
    }

    // 7. Удаление (remove_if + erase)
    std::cout << "\n7. Удаляем возвращённые:\n";
    manager.RemoveReturned();
    std::cout << "  Осталось выдач: " << manager.Loans().size() << "\n";

    // 8. Представления (views::filter + transform)
    std::cout << "\n8. Должники с просрочкой > 10 дней:\n";
    for (const auto& name : manager.DebtorNames()) {
        std::cout << "  " << name << "\n";
    }

    // 9. Захват переменных
    std::cout << "\n9. Захват переменных:\n";
    int limit = 10;
    auto byValue = [limit](const Loan& l) { return l.overdueDays > limit; };
    auto byReference = [&limit](const Loan& l) { return l.overdueDays > limit; };
    limit = 30;
    std::cout << "  По значению (limit=10): " << std::ranges::count_if(manager.Loans(), byValue) << " шт.\n";
    std::cout << "  По ссылке (limit=30):   " << std::ranges::count_if(manager.Loans(), byReference) << " шт.\n";

    // 10. std::function в поле (смена поведения)
    std::cout << "\n10. Смена политики штрафа:\n";
    std::cout << "  До смены (10 руб/день): " << manager.FineFor({ "Тест", "Тест", 12, false }) << "\n";
    manager.SetPolicy([](int days) { return Rubles{ 5 } * days; });
    std::cout << "  После смены (5 руб/день): " << manager.FineFor({ "Тест", "Тест", 12, false }) << "\n";

    // 11. std::variant + std::visit
    std::cout << "\n11. Оплата (std::variant):\n";
    std::vector<Payment> payments{
        Cash{ Rubles{ 120 } },
        Card{ Rubles{ 400 }, "4421" },
        Bonus{ "сотрудник" }
    };
    for (const auto& p : payments) {
        std::visit(Overloaded{
            [](const Cash& c) { std::cout << "  наличными " << c.amount << "\n"; },
            [](const Card& c) { std::cout << "  картой *" << c.lastDigits << " " << c.amount << "\n"; },
            [](const Bonus& b) { std::cout << "  списан: " << b.reason << "\n"; }
        }, p);
    }

    // 12. Обобщённая лямбда
    std::cout << "\n12. Обобщённая лямбда:\n";
    auto printContainer = [](const auto& container) {
        for (const auto& item : container) std::cout << "  " << item << "\n";
    };
    std::cout << "  Вектор выдач:\n";
    printContainer(manager.Loans());
    std::cout << "  Массив тарифов:\n";
    printContainer(manager.DailyFines());

    // 13. Очередь и остатки
    manager.PrintWaitlist();
    manager.PrintStock();


    std::cout << "\nПрограмма завершена\n";
    return 0;
}