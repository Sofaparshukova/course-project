#pragma once
#include "loan.hpp"
#include "rubles.hpp"
#include <array>
#include <vector>
#include <list>
#include <map>
#include <span>
#include <algorithm>
#include <ranges>
#include <functional>
#include <iostream>

namespace kitchen {

enum class UserCategory { eGuest, eChef, eStaff };

class KitchenManager {
private:
    // 1. std::array- тарифы штрафов для 3 категорий пользователей
    inline static const std::array<Rubles, 3> DAILY_FINE{
        Rubles{ 10 }, // гость
        Rubles{ 5 },  // повар
        Rubles{ 0 }   // сотрудник
    };

    // 2. std::vector- список выдач продуктов
    std::vector<Loan> m_loans;

    // 3. std::list- очередь на дефицитный продукт (например, на молоко)
    std::list<std::string> m_waitlist;

    // 4. std::map-остатки продуктов на складе (название - количество)
    std::map<std::string, double> m_stock{
        { "Молоко", 10.0 },
        { "Мясо", 5.0 },
        { "Сыр", 2.0 }
    };

    // 5. std::function- политика расчета штрафа
    std::function<Rubles(int)> m_policy;

public:
    KitchenManager() {
        // По умолчанию штраф 10 руб/день
        m_policy = [](int days) { return Rubles{ 10 } * days; };
    }

    void SetPolicy(std::function<Rubles(int)> policy) {
        m_policy = std::move(policy);
    }

    Rubles FineFor(const Loan& loan) const {
        return m_policy(loan.overdueDays);
    }

    void AddLoan(const Loan& loan) {
        m_loans.push_back(loan);
    }

    const std::vector<Loan>& Loans() const { return m_loans; }

    // Алгоритмы

    // Сортировка выдач по просрочке (по убыванию)
    void SortByOverdue() {
        std::ranges::sort(m_loans, [](const Loan& a, const Loan& b) {
            return a.overdueDays > b.overdueDays;
        });
    }

    // Найти первую просроченную выдачу
    const Loan* FindFirstOverdue() const {
        auto it = std::ranges::find_if(m_loans, [](const Loan& loan) {
            return loan.overdueDays > 0 && !loan.returned;
        });
        return (it != m_loans.end()) ? &(*it) : nullptr;
    }

    // Получить список невозвращённых просрочек
    std::vector<Loan> GetOverdueLoans() const {
        std::vector<Loan> overdue;
        std::ranges::copy_if(m_loans, std::back_inserter(overdue), [](const Loan& loan) {
            return loan.overdueDays > 0 && !loan.returned;
        });
        return overdue;
    }

    // Посчитать штрафы по всем выдачам
    std::vector<Rubles> GetAllFines() const {
        std::vector<Rubles> fines;
        std::ranges::transform(m_loans, std::back_inserter(fines), [this](const Loan& loan) {
            return m_policy(loan.overdueDays);
        });
        return fines;
    }

    // Проверить, есть ли должник(просрочка > 30 дней)
    bool HasBigDebtor() const {
        return std::ranges::any_of(m_loans, [](const Loan& loan) {
            return loan.overdueDays > 30;
        });
    }

    // Найти самую долгую просрочку
    const Loan* GetWorstLoan() const {
        auto it = std::ranges::max_element(m_loans, [](const Loan& a, const Loan& b) {
            return a.overdueDays < b.overdueDays;
        });
        return (it != m_loans.end()) ? &(*it) : nullptr;
    }

    // Удалить все возвращённые выдачи
    void RemoveReturned() {
        std::erase_if(m_loans, [](const Loan& loan) { return loan.returned; });
    }

    //  имена должников с просрочкой > 10 дней
    std::vector<std::string> DebtorNames() const {
        auto isDebtor = [](const Loan& loan) { return loan.overdueDays > 10; };
        auto nameOf = [](const Loan& loan) { return loan.user; };
        auto view = m_loans | std::views::filter(isDebtor) | std::views::transform(nameOf);
        return { view.begin(), view.end() };
    }

    // Сумма штрафов для любого диапазона
    static Rubles TotalFines(std::span<const Rubles> fines) {
        Rubles sum{};
        for (const auto& f : fines) sum += f;
        return sum;
    }

    // Очередь на дефицитный продукт 
    void AddToWaitlist(const std::string& user) {
        m_waitlist.push_back(user);
    }

    void RemoveFromWaitlist(const std::string& user) {
        auto it = std::ranges::find(m_waitlist, user);
        if (it != m_waitlist.end()) m_waitlist.erase(it);
    }

    void PrintWaitlist() const {
        std::cout << "Очередь на дефицит: ";
        for (const auto& u : m_waitlist) std::cout << u << " ";
        std::cout << "\n";
    }

    //Остатки на складе 
    void AddStock(const std::string& product, double amount) {
        m_stock[product] += amount;
    }

    void PrintStock() const {
        std::cout << "Остатки на складе:\n";
        for (const auto& [product, amount] : m_stock) {
            std::cout << "  " << product << ": " << amount << " кг\n";
        }
    }

    const std::array<Rubles, 3>& DailyFines() const { return DAILY_FINE; }
};

} 