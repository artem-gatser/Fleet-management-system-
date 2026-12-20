#pragma once

#include "money.hpp"
#include "rental_exceptions.hpp"

#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <utility>

namespace rental
{

    // Паттерн «Стратегия»: интерфейс политики расчёта стоимости аренды и штрафа за просрочку (правило 5)
    class IRentalPricingPolicy
    {
    public:
        virtual ~IRentalPricingPolicy() = default;

        // Вычисляет базовую стоимость аренды за плановое количество суток
        [[nodiscard]] virtual Money CalculateBaseCost(Money dailyRate, std::uint32_t plannedDays) const = 0;

        // Вычисляет штраф за каждый день просрочки возврата
        [[nodiscard]] virtual Money CalculateLatePenalty(Money dailyRate, std::uint32_t overdueDays) const = 0;

        // Возвращает краткое название тарифной политики
        [[nodiscard]] virtual std::string GetName() const = 0;
    };

    // Стандартный тариф: 100% суточной ставки, штраф за просрочку — 150% суточной ставки за день
    class StandardPricingPolicy final : public IRentalPricingPolicy
    {
    private:
        static constexpr std::uint32_t OVERDUE_PENALTY_PERCENT = 150;

    public:
        StandardPricingPolicy() = default;
        StandardPricingPolicy(const StandardPricingPolicy&) = default;
        StandardPricingPolicy(StandardPricingPolicy&&) noexcept = default;
        StandardPricingPolicy& operator=(const StandardPricingPolicy&) = default;
        StandardPricingPolicy& operator=(StandardPricingPolicy&&) noexcept = default;
        ~StandardPricingPolicy() override = default;

        [[nodiscard]] Money CalculateBaseCost(Money dailyRate, std::uint32_t plannedDays) const override
        {
            return dailyRate * static_cast<std::int64_t>(plannedDays);
        }

        [[nodiscard]] Money CalculateLatePenalty(Money dailyRate, std::uint32_t overdueDays) const override
        {
            if (overdueDays == 0)
            {
                return Money{};
            }

            // Штраф за один день просрочки составляет 150% от базовой суточной ставки
            const Money dailyPenalty = dailyRate.ScaleByPercent(OVERDUE_PENALTY_PERCENT);
            return dailyPenalty * static_cast<std::int64_t>(overdueDays);
        }

        [[nodiscard]] std::string GetName() const override
        {
            return "Standard (100% rate, 150% late penalty)";
        }
    };

    // Льготный тариф со скидкой: уменьшенная базовая стоимость и сниженный штраф за просрочку (120%)
    class DiscountPricingPolicy final : public IRentalPricingPolicy
    {
    private:
        static constexpr std::uint32_t MAX_DISCOUNT_PERCENT = 90;
        static constexpr std::uint32_t FULL_PERCENT = 100;
        static constexpr std::uint32_t OVERDUE_PENALTY_PERCENT = 120;

        std::uint32_t m_discountPercent{ 20 }; // Размер скидки в процентах

    public:
        explicit DiscountPricingPolicy(std::uint32_t discountPercent = 20)
            : m_discountPercent{ discountPercent }
        {
            if (m_discountPercent == 0 || m_discountPercent > MAX_DISCOUNT_PERCENT)
            {
                throw InvalidRentalParameterException{ "discount percent must be in range [1, 90]" };
            }
        }

        DiscountPricingPolicy(const DiscountPricingPolicy&) = default;
        DiscountPricingPolicy(DiscountPricingPolicy&&) noexcept = default;
        DiscountPricingPolicy& operator=(const DiscountPricingPolicy&) = default;
        DiscountPricingPolicy& operator=(DiscountPricingPolicy&&) noexcept = default;
        ~DiscountPricingPolicy() override = default;

        [[nodiscard]] std::uint32_t GetDiscountPercent() const noexcept
        {
            return m_discountPercent;
        }

        [[nodiscard]] Money CalculateBaseCost(Money dailyRate, std::uint32_t plannedDays) const override
        {
            const Money rawCost = dailyRate * static_cast<std::int64_t>(plannedDays);
            return rawCost.ScaleByPercent(FULL_PERCENT - m_discountPercent);
        }

        [[nodiscard]] Money CalculateLatePenalty(Money dailyRate, std::uint32_t overdueDays) const override
        {
            if (overdueDays == 0)
            {
                return Money{};
            }

            const Money dailyPenalty = dailyRate.ScaleByPercent(OVERDUE_PENALTY_PERCENT);
            return dailyPenalty * static_cast<std::int64_t>(overdueDays);
        }

        [[nodiscard]] std::string GetName() const override
        {
            return "Discount (-" + std::to_string(m_discountPercent) + "%, 120% late penalty)";
        }
    };

    // Гибкий тариф на базе std::function (ЛР 7): позволяет задавать правила расчёта лямбдами
    class CustomPricingPolicy final : public IRentalPricingPolicy
    {
    public:
        using BaseCostFunc = std::function<Money(Money, std::uint32_t)>;
        using LatePenaltyFunc = std::function<Money(Money, std::uint32_t)>;

    private:
        std::string m_name{};
        BaseCostFunc m_baseCostFunc{};
        LatePenaltyFunc m_latePenaltyFunc{};

    public:
        CustomPricingPolicy(std::string_view name, BaseCostFunc baseCostFunc, LatePenaltyFunc latePenaltyFunc)
            : m_name{ name }
            , m_baseCostFunc{ std::move(baseCostFunc) }
            , m_latePenaltyFunc{ std::move(latePenaltyFunc) }
        {
            if (m_name.empty())
            {
                throw InvalidRentalParameterException{ "custom pricing policy name must not be empty" };
            }

            if (!m_baseCostFunc || !m_latePenaltyFunc)
            {
                throw InvalidRentalParameterException{ "custom pricing policy callbacks must not be empty" };
            }
        }

        CustomPricingPolicy() = delete;
        CustomPricingPolicy(const CustomPricingPolicy&) = default;
        CustomPricingPolicy(CustomPricingPolicy&&) noexcept = default;
        CustomPricingPolicy& operator=(const CustomPricingPolicy&) = default;
        CustomPricingPolicy& operator=(CustomPricingPolicy&&) noexcept = default;
        ~CustomPricingPolicy() override = default;

        [[nodiscard]] Money CalculateBaseCost(Money dailyRate, std::uint32_t plannedDays) const override
        {
            return m_baseCostFunc(dailyRate, plannedDays);
        }

        [[nodiscard]] Money CalculateLatePenalty(Money dailyRate, std::uint32_t overdueDays) const override
        {
            return m_latePenaltyFunc(dailyRate, overdueDays);
        }

        [[nodiscard]] std::string GetName() const override
        {
            return m_name;
        }
    };

} // namespace rental