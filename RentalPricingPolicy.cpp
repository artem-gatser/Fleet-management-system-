#include "RentalPricingPolicy.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <utility>

namespace rental
{
    RentalPricingPolicy::RentalPricingPolicy(std::function<Money(int)> calculateFee)
        : m_calculateFee{ std::move(calculateFee) }
    {
        if (!m_calculateFee)
        {
            throw std::invalid_argument("Pricing policy must not be empty");
        }
    }

    void RentalPricingPolicy::SetPolicy(std::function<Money(int)> calculateFee)
    {
        if (!calculateFee)
        {
            throw std::invalid_argument("New pricing policy must not be empty");
        }
        m_calculateFee = std::move(calculateFee);
    }

    Money RentalPricingPolicy::CalculateForHours(int hours) const
    {
        return m_calculateFee(hours);
    }

    void RunPricingPolicyDemo()
    {
        std::cout << "std::function in member field (switching behavior with lambdas)\n";

        // 1. Базовый тариф: 500 руб. за каждый час аренды
        RentalPricingPolicy policy{ [](int hours) {
            return Money{ 500, 0 } * hours;
        } };
        std::cout << "Base rate (6 h): " << policy.CalculateForHours(6) << "\n";

        // 2. Замена поведения: пакетный/ограниченный тариф (350 руб./ч, но не больше 3000 руб.)
        policy.SetPolicy([](int hours) {
            const Money raw = Money{ 350, 0 } * hours;
            const Money cap{ 3000, 0 };
            return std::min(raw, cap);
            });
        std::cout << "Capped rate (6 h): " << policy.CalculateForHours(6) << "\n";
        std::cout << "Capped rate (12 h): " << policy.CalculateForHours(12) << "\n";
    }
} // namespace rental