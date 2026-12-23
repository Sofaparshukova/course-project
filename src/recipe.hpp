#pragma once
#include "storage.hpp"
#include <string>
#include <vector>
#include <utility>

namespace kitchen {

class Recipe {
private:
    std::string m_name;
    std::vector<std::pair<std::string, double>> m_ingredients;
    int m_timeMinutes;
    std::string m_deviceName;

public:
    Recipe(std::string name, std::vector<std::pair<std::string, double>> ingredients,
           int time, std::string deviceName)
        : m_name{ std::move(name) }, m_ingredients{ std::move(ingredients) },
          m_timeMinutes{ time }, m_deviceName{ std::move(deviceName) } {}

    const std::string& GetName() const { return m_name; }
    int GetTime() const { return m_timeMinutes; }
    const std::string& GetDeviceName() const { return m_deviceName; }

    const std::vector<std::pair<std::string, double>>& Ingredients() const {
        return m_ingredients;
    }

    bool CanCook(const IStorage& fridge, const IStorage& cabinet) const {
        for (const auto& [name, amount] : m_ingredients)
            if (!fridge.Has(name, amount) && !cabinet.Has(name, amount)) return false;
        return true;
    }

    std::vector<std::string> MissingIngredients(const IStorage& fridge, const IStorage& cabinet) const {
        std::vector<std::string> missing;
        for (const auto& [name, amount] : m_ingredients)
            if (!fridge.Has(name, amount) && !cabinet.Has(name, amount)) missing.push_back(name);
        return missing;
    }
};

} // namespace kitchen