#pragma once
#include "base_product.hpp"
#include <concepts>
#include <vector>
#include <memory>
#include <string>
#include <iostream>

namespace kitchen {

template <typename T>
requires std::derived_from<T, BaseProduct>
class KitchenCatalog {
private:
    std::string m_name;
    std::vector<std::unique_ptr<T>> m_items;

public:
    explicit KitchenCatalog(std::string_view name) : m_name{ name } {}

    void Add(std::unique_ptr<T> item) {
        m_items.push_back(std::move(item));
    }

    [[nodiscard]] std::size_t Size() const { return m_items.size(); }

    T& operator[](std::size_t index) { return *m_items.at(index); }
    const T& operator[](std::size_t index) const { return *m_items.at(index); }

    [[nodiscard]] std::size_t CountAvailable() const {
        std::size_t count = 0;
        for (const auto& item : m_items) {           
            if (auto* c = dynamic_cast<IConsumable*>(item.get())) {
                if (c->IsAvailable()) {
                    ++count;
                }
            }
        }
        return count;
    }

    // Шаблонный метод
    template <typename U>
    requires std::derived_from<U, T>
    void TakeAll(KitchenCatalog<U>& other) {
        for (auto& item : other.m_items) {
            m_items.push_back(std::move(item));
        }
        other.m_items.clear();
    }

   
    template <typename U>
    requires std::derived_from<U, BaseProduct>
    friend class KitchenCatalog;
};

} 