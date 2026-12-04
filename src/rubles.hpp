#pragma once
#include <iostream>
#include <iomanip>
#include <compare>

namespace kitchen {

class Rubles {
private:
    long long m_kopecks{ 0 };

public:
    Rubles() = default;
    explicit Rubles(long long rubles, int kopecks = 0)
        : m_kopecks{ rubles * 100 + kopecks } {}

    // Составное присваивание - метод
    Rubles& operator+=(Rubles other) {
        m_kopecks += other.m_kopecks;
        return *this;
    }

    // Бинарный оператор - свободная функция
    friend Rubles operator+(Rubles left, Rubles right) {
        left += right;
        return left;
    }

    // Умножение на число
    friend Rubles operator*(Rubles price, int count) {
        price.m_kopecks *= count;
        return price;
    }

    // Умножение число * деньги 
    friend Rubles operator*(int count, Rubles price) {
        return price * count;
    }

    // сразу дает ==, !=, <, <=, >, >=
    auto operator<=>(const Rubles&) const = default;

    // Дружественный оператор вывода
    friend std::ostream& operator<<(std::ostream& out, Rubles money) {
        return out << money.m_kopecks / 100 << ","
                   << std::setw(2) << std::setfill('0') << money.m_kopecks % 100
                   << std::setfill(' ') << " руб.";
    }
};

} 