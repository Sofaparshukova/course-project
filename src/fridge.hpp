#pragma once
#include "storage.hpp"
#include <vector>
#include <memory>
#include <stdexcept>
#include <iostream>

namespace kitchen {

class Fridge : public IStorage {
private:
    double m_capacity;
    double m_used{ 0.0 };
    std::vector<std::unique_ptr<BaseProduct>> m_products;

public:
    explicit Fridge(double capacity) : m_capacity{ capacity } {}

    void Add(std::unique_ptr<BaseProduct> product) override {
        if (m_used + product->GetQuantity() > m_capacity)
            throw std::runtime_error("Холодильник переполнен");
        m_used += product->GetQuantity();
        m_products.push_back(std::move(product));
    }

    bool Has(const std::string& name, double amount) const override {
        for (const auto& p : m_products)
            if (p->GetName() == name && p->GetQuantity() >= amount) return true;
        return false;
    }

    void Use(const std::string& name, double amount) override {
        for (auto& p : m_products) {
            if (p->GetName() == name && p->GetQuantity() >= amount) {
                p->Use(amount);
                m_used -= amount;
                return;
            }
        }
    }

    void CheckExpiry() override {
        for (auto it = m_products.begin(); it != m_products.end(); ) {
            if ((*it)->IsExpired()) {
                std::cout << "  [просрочен] " << (*it)->GetName() << " — удалён\n";
                m_used -= (*it)->GetQuantity();
                it = m_products.erase(it);
            } else ++it;
        }
    }

    void Print() const override {
        if (m_products.empty()) { std::cout << "  (холодильник пуст)\n"; return; }
        for (const auto& p : m_products)
            std::cout << "  " << p->Describe() << "\n";
        std::cout << "  Занято: " << m_used << " / " << m_capacity << " кг\n";
    }

    int Count() const override { return (int)m_products.size(); }
};

} // namespace kitchen