#pragma once
#include <concepts>
#include <stdexcept>
#include <iostream>

namespace kitchen {

// Концепт: тип должен быть числом
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

// Шаблонная функция: вычисляет процент
template <Numeric T>
[[nodiscard]] double Percent(T part, T whole) {
    if (whole == 0) {
        throw std::invalid_argument("Percent: whole == 0");
    }
    return 100.0 * static_cast<double>(part) / static_cast<double>(whole);
}

} 