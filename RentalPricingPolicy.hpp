#pragma once

#include <functional>

#include "Money.hpp"

namespace rental
{
    class RentalPricingPolicy
    {
    private:
        std::function<Money(int)> m_calculateFee{};

    public:
        explicit RentalPricingPolicy(std::function<Money(int)> calculateFee);

        void SetPolicy(std::function<Money(int)> calculateFee);
        [[nodiscard]] Money CalculateForHours(int hours) const;
    };

    void RunPricingPolicyDemo();
} // namespace rental