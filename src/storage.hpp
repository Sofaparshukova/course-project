#pragma once
#include "base_product.hpp"
#include <vector>
#include <memory>
#include <iostream>

namespace kitchen {

class IStorage {
public:
    virtual ~IStorage() = default;
    virtual void Add(std::unique_ptr<BaseProduct> product) = 0;
    virtual bool Has(const std::string& name, double amount) const = 0;
    virtual void Use(const std::string& name, double amount) = 0;
    virtual void Print() const = 0;
    virtual int Count() const = 0;
    virtual void CheckExpiry() = 0;
};

class Cabinet : public IStorage {
private:
    std::vector<std::unique_ptr<BaseProduct>> m_products;

public:
    void Add(std::unique_ptr<BaseProduct> product) override {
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
                return;
            }
        }
    }

    void CheckExpiry() override { }

    void Print() const override {
        if (m_products.empty()) { std::cout << "  (шкаф пуст)\n"; return; }
        for (const auto& p : m_products)
            std::cout << "  " << p->Describe() << "\n";
    }

    int Count() const override { return (int)m_products.size(); }
};

} // namespace kitchen