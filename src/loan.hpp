#pragma once
#include <string>
#include <iostream>

namespace kitchen {

// кто получил продукт, когда, сколько дней просрочки
struct Loan {
    std::string user{};       // Кому выдали (повар, гость)
    std::string product{};    // Название продукта
    int overdueDays{ 0 };     // Дней просрочки
    bool returned{ false };   // Вернули ли продукт
};

// Перегрузка вывода
inline std::ostream& operator<<(std::ostream& out, const Loan& loan) {
    return out << loan.user << " — " << loan.product
               << (loan.returned ? " [возвращено]" : " [на руках]")
               << ", просрочка: " << loan.overdueDays << " дн.";
}

} // namespace kitchen