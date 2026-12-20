#pragma once

#include "money.hpp"
#include "rental_exceptions.hpp"

#include <concepts>
#include <span>

namespace rental
{

    // Концепт C++20 (ЛР 6): допускает только целые и вещественные числовые типы
    template <typename T>
    concept NumericValue = std::integral<T> || std::floating_point<T>;

    // Шаблонная функция для расчёта доли (в процентах) с ограничением через концепт
    template <NumericValue T>
    [[nodiscard]] double CalculatePercent(T part, T whole)
    {
        if (whole == T{})
        {
            throw InvalidRentalParameterException{ "CalculatePercent: denominator (whole) must not be zero" };
        }

        return 100.0 * static_cast<double>(part) / static_cast<double>(whole);
    }

    // Подсчёт общей суммы по любому непрерывному диапазону Money через std::span (ЛР 7)
    [[nodiscard]] inline Money SumAmounts(std::span<const Money> amounts) noexcept
    {
        Money total{};
        for (const Money amount : amounts)
        {
            total += amount;
        }

        return total;
    }

} // namespace rental