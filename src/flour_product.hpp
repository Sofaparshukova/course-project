#pragma once
#include "base_product.hpp"

namespace kitchen {

class FlourProduct : public BaseProduct {
public:
    FlourProduct(std::string_view name, double quantity) : BaseProduct{ name, quantity } {}
    int GetShelfLifeDays() const override { return 180; }
    std::string Describe() const override { return BaseProduct::Describe() + ", мука (шкаф)"; }
    std::unique_ptr<BaseProduct> Clone() const override { return std::make_unique<FlourProduct>(*this); }
};

} // namespace kitchen