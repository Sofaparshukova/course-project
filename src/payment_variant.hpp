#pragma once
#include "rubles.hpp"
#include <variant>
#include <string>
#include <iostream>

namespace kitchen {

struct Cash {
    Rubles amount{};
};

struct Card {
    Rubles amount{};
    std::string lastDigits{};
};

struct Bonus {
    std::string reason{};
};

using Payment = std::variant<Cash, Card, Bonus>;

// Шаблон для сборки нескольких лямбд в один обработчик 
template <typename... Handlers>
struct Overloaded : Handlers... {
    using Handlers::operator()...;
};

} 