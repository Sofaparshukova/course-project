#pragma once
#include "loan.hpp"
#include "rubles.hpp"
#include "base_product.hpp"
#include "dairy_product.hpp"
#include "meat_product.hpp"
#include "kefir_product.hpp"
#include "user.hpp"
#include "fridge.hpp"
#include "storage.hpp"
#include "recipe.hpp"
#include "smart_device.hpp"
#include "shopping_list.hpp"
#include <array>
#include <vector>
#include <list>
#include <map>
#include <span>
#include <algorithm>
#include <ranges>
#include <functional>
#include <iostream>
#include <memory>
#include <string>

namespace kitchen {

enum class UserCategory { eGuest, eChef, eStaff };

class KitchenManager {
private:
    inline static const std::array<Rubles, 3> DAILY_FINE{
        Rubles{ 10 }, Rubles{ 5 }, Rubles{ 0 }
    };

    std::vector<Loan> m_loans;
    std::list<std::string> m_waitlist;
    std::map<std::string, double> m_stock{
        { "Молоко", 10.0 }, { "Мясо", 5.0 }, { "Сыр", 2.0 }
    };
    std::function<Rubles(int)> m_policy;

    Fridge m_fridge{ 10.0 };
    Cabinet m_cabinet;
    std::vector<std::unique_ptr<Recipe>> m_recipes;
    std::vector<std::unique_ptr<SmartDevice>> m_devices;
    ShoppingList m_shopping;

    std::map<std::string, User> m_users;
    std::vector<std::unique_ptr<BaseProduct>> m_products;

public:
    KitchenManager() {
        m_policy = [](int days) { return Rubles{ 10 } * days; };
        m_devices.push_back(std::make_unique<Oven>());
        m_devices.push_back(std::make_unique<CoffeeMachine>());
    }

    Fridge& FridgeRef() { return m_fridge; }
    Cabinet& CabinetRef() { return m_cabinet; }

    void PrintFridge() const { m_fridge.Print(); }
    void PrintCabinet() const { m_cabinet.Print(); }
    void CheckExpiry() {
        int before = m_fridge.Count();
        m_fridge.CheckExpiry();
        if (before == m_fridge.Count())
            std::cout << "  Все продукты в холодильнике свежие\n";
    }

    void AddRecipe(std::unique_ptr<Recipe> recipe) { m_recipes.push_back(std::move(recipe)); }

    void PrintRecipes() const {
        if (m_recipes.empty()) { std::cout << "  (рецептов нет)\n"; return; }
        for (const auto& r : m_recipes) {
            std::cout << "  " << r->GetName() << " (" << r->GetTime()
                      << " мин., техника: " << r->GetDeviceName() << ")\n";
            std::cout << "    Ингредиенты: ";
            for (const auto& [name, amount] : r->Ingredients())
                std::cout << name << " " << amount << " кг; ";
            std::cout << "\n";
        }
    }

    void AddUser(const User& user) { m_users[user.Name()] = user; }

    void PrintUsers() const {
        if (m_users.empty()) { std::cout << "  (пользователей нет)\n"; return; }
        for (const auto& [name, u] : m_users)
            std::cout << "  " << name << " — " << u.RoleName() << "\n";
    }

    User* FindUser(const std::string& name) {
        auto it = m_users.find(name);
        return it != m_users.end() ? &it->second : nullptr;
    }

    bool UserExists(const std::string& name) const { return m_users.count(name) > 0; }

    bool CanUser(const std::string& name, Permission p) const {
        auto it = m_users.find(name);
        return it != m_users.end() && it->second.Has(p);
    }

    void GrantPermission(const std::string& name, Permission p) {
        auto it = m_users.find(name);
        if (it != m_users.end()) it->second.Grant(p);
    }

    void RevokePermission(const std::string& name, Permission p) {
        auto it = m_users.find(name);
        if (it != m_users.end()) it->second.Revoke(p);
    }

    bool IssueProduct(const std::string& user, const std::string& productName, int overdueDays) {
        if (!UserExists(user)) { std::cout << "  Пользователь не найден: " << user << "\n"; return false; }
        if (!CanUser(user, Permission::eIssue)) { std::cout << "  У пользователя " << user << " нет права на выдачу\n"; return false; }

        for (const auto& p : m_products) {
            if (p->GetName() == productName) {
                m_loans.push_back({ user, productName, overdueDays, false });
                std::cout << "  Выдано: " << productName << " пользователю " << user << "\n";
                return true;
            }
        }
        std::cout << "  Продукт не найден: " << productName << "\n";
        return false;
    }

    void AddProduct(std::unique_ptr<BaseProduct> product) { m_products.push_back(std::move(product)); }

    void PrintProducts() const {
        if (m_products.empty()) { std::cout << "  (продуктов нет)\n"; return; }
        for (const auto& p : m_products)
            std::cout << "  " << p->Describe() << "\n";
    }

    bool CookDish(const std::string& userName, const std::string& recipeName, int deviceIndex = 0) {
        auto* user = FindUser(userName);
        if (!user) { std::cout << "  Пользователь не найден\n"; return false; }

        auto* recipe = FindRecipe(recipeName);
        if (!recipe) { std::cout << "  Рецепт не найден\n"; return false; }

        if (!recipe->CanCook(m_fridge, m_cabinet)) {
            auto missing = recipe->MissingIngredients(m_fridge, m_cabinet);
            std::cout << "  [нехватка продуктов] В хранилищах не хватает:\n";
            for (const auto& m : missing) {
                std::cout << "    - " << m << "\n";
                m_shopping.Add(m);
            }
            return false;
        }

        if (deviceIndex < 0 || deviceIndex >= (int)m_devices.size()) {
            std::cout << "  Техника не найдена\n"; return false;
        }
        auto& device = *m_devices[deviceIndex];
        if (device.IsBroken()) {
            std::cout << "  [неисправность] " << device.Describe() << " не работает\n";
            return false;
        }

        device.Start(recipe->GetTime());
        std::cout << "  Блюдо «" << recipe->GetName() << "» готовится...\n";
        device.Stop();

        for (const auto& [name, amount] : recipe->Ingredients()) {
            if (m_fridge.Has(name, amount)) m_fridge.Use(name, amount);
            else if (m_cabinet.Has(name, amount)) m_cabinet.Use(name, amount);
        }

        std::cout << "  Продукты списаны из хранилищ\n";
        return true;
    }

    void PrintDevices() const {
        for (size_t i = 0; i < m_devices.size(); ++i) {
            std::cout << "  " << i << ". " << m_devices[i]->Describe()
                      << (m_devices[i]->IsBroken() ? " [неисправна]" : "") << "\n";
        }
    }

    void AddToShopping(const std::string& item) { m_shopping.Add(item); }
    void PrintShopping() const { m_shopping.Print(); }

    // --- Оставляем старые методы из ЛР7 (чтобы не сломать) ---
    void SetPolicy(std::function<Rubles(int)> policy) { m_policy = std::move(policy); }
    Rubles FineFor(const Loan& loan) const { return m_policy(loan.overdueDays); }
    void AddLoan(const Loan& loan) { m_loans.push_back(loan); }
    const std::vector<Loan>& Loans() const { return m_loans; }

    void SortByOverdue() {
        std::ranges::sort(m_loans, [](const Loan& a, const Loan& b) {
            return a.overdueDays > b.overdueDays;
        });
    }

    const Loan* FindFirstOverdue() const {
        auto it = std::ranges::find_if(m_loans, [](const Loan& loan) {
            return loan.overdueDays > 0 && !loan.returned;
        });
        return (it != m_loans.end()) ? &(*it) : nullptr;
    }

    std::vector<Loan> GetOverdueLoans() const {
        std::vector<Loan> overdue;
        std::ranges::copy_if(m_loans, std::back_inserter(overdue), [](const Loan& loan) {
            return loan.overdueDays > 0 && !loan.returned;
        });
        return overdue;
    }

    std::vector<Rubles> GetAllFines() const {
        std::vector<Rubles> fines;
        std::ranges::transform(m_loans, std::back_inserter(fines), [this](const Loan& loan) {
            return m_policy(loan.overdueDays);
        });
        return fines;
    }

    bool HasBigDebtor() const {
        return std::ranges::any_of(m_loans, [](const Loan& loan) {
            return loan.overdueDays > 30;
        });
    }

    const Loan* GetWorstLoan() const {
        auto it = std::ranges::max_element(m_loans, [](const Loan& a, const Loan& b) {
            return a.overdueDays < b.overdueDays;
        });
        return (it != m_loans.end()) ? &(*it) : nullptr;
    }

    void RemoveReturned() {
        std::erase_if(m_loans, [](const Loan& loan) { return loan.returned; });
    }

    std::vector<std::string> DebtorNames() const {
        auto isDebtor = [](const Loan& loan) { return loan.overdueDays > 10; };
        auto nameOf = [](const Loan& loan) { return loan.user; };
        auto view = m_loans | std::views::filter(isDebtor) | std::views::transform(nameOf);
        return { view.begin(), view.end() };
    }

    static Rubles TotalFines(std::span<const Rubles> fines) {
        Rubles sum{};
        for (const auto& f : fines) sum += f;
        return sum;
    }

    void AddToWaitlist(const std::string& user) { m_waitlist.push_back(user); }
    void RemoveFromWaitlist(const std::string& user) {
        auto it = std::ranges::find(m_waitlist, user);
        if (it != m_waitlist.end()) m_waitlist.erase(it);
    }
    void PrintWaitlist() const {
        std::cout << "Очередь на дефицит: ";
        for (const auto& u : m_waitlist) std::cout << u << " ";
        std::cout << "\n";
    }

    void AddStock(const std::string& product, double amount) { m_stock[product] += amount; }
    void PrintStock() const {
        std::cout << "Остатки на складе:\n";
        for (const auto& [product, amount] : m_stock)
            std::cout << "  " << product << ": " << amount << " кг\n";
    }

    const std::array<Rubles, 3>& DailyFines() const { return DAILY_FINE; }

private:
    Recipe* FindRecipe(const std::string& name) {
        for (auto& r : m_recipes)
            if (r->GetName() == name) return r.get();
        return nullptr;
    }
};

} // namespace kitchen