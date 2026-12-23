#pragma once
#include "base_product.hpp"

namespace kitchen {

class CoffeeProduct : public BaseProduct {
public:
    CoffeeProduct(std::string_view name, double quantity) : BaseProduct{ name, quantity } {}
    int GetShelfLifeDays() const override { return 365; }
    std::string Describe() const override { return BaseProduct::Describe() + ", кофе (шкаф)"; }
    std::unique_ptr<BaseProduct> Clone() const override { return std::make_unique<CoffeeProduct>(*this); }
};

} // namespace kitchen