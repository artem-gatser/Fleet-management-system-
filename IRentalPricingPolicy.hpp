#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <utility>

namespace rental
{
    // Интерфейс объекта поведения
    class IRentalPricingPolicy
    {
    public:
        virtual ~IRentalPricingPolicy() = default;
        [[nodiscard]] virtual double CalculatePrice(double dailyRate, std::uint32_t days) const = 0;
        [[nodiscard]] virtual std::string_view GetName() const = 0;
    };

    // Реализация 1: обычный тариф
    class StandardPricing final : public IRentalPricingPolicy
    {
    public:
        [[nodiscard]] double CalculatePrice(double dailyRate, std::uint32_t days) const override
        {
            return dailyRate * static_cast<double>(days);
        }

        [[nodiscard]] std::string_view GetName() const override
        {
            return "Standard";
        }
    };

    // Реализация 2: скидка 20%
    class DiscountPricing final : public IRentalPricingPolicy
    {
    public:
        [[nodiscard]] double CalculatePrice(double dailyRate, std::uint32_t days) const override
        {
            return dailyRate * static_cast<double>(days) * 0.8;
        }

        [[nodiscard]] std::string_view GetName() const override
        {
            return "Discount (-20%)";
        }
    };

    // Объект, поведение которого меняется через стратегию в unique_ptr
    class RentalOrder
    {
    private:
        std::string m_title{};
        double m_dailyRate{ 0.0 };
        std::unique_ptr<IRentalPricingPolicy> m_policy{};

    public:
        RentalOrder(std::string_view title, double dailyRate, std::unique_ptr<IRentalPricingPolicy> policy)
            : m_title{ title }
            , m_dailyRate{ dailyRate }
            , m_policy{ std::move(policy) }
        {}

        void SetPolicy(std::unique_ptr<IRentalPricingPolicy> policy)
        {
            m_policy = std::move(policy);
        }

        [[nodiscard]] double Total(std::uint32_t days) const
        {
            return m_policy->CalculatePrice(m_dailyRate, days);
        }

        [[nodiscard]] std::string_view PolicyName() const
        {
            return m_policy->GetName();
        }
    };
} // namespace rental