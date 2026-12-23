#pragma once
#include <vector>
#include <string>
#include <algorithm>
#include <iostream>

namespace kitchen {

class ShoppingList {
private:
    std::vector<std::string> m_items;

public:
    void Add(const std::string& item) {
        if (std::find(m_items.begin(), m_items.end(), item) == m_items.end())
            m_items.push_back(item);
    }

    void Clear() { m_items.clear(); }

    void Print() const {
        if (m_items.empty()) { std::cout << "  (список покупок пуст)\n"; return; }
        for (const auto& i : m_items) std::cout << "  - " << i << "\n";
    }
};

} // namespace kitchen