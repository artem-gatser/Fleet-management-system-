#pragma once

#include <concepts>
#include <stdexcept>

namespace rental
{
    // Концепт: допускает только арифметические типы (целые и числа с плавающей точкой)
    template <typename T>
    concept NumericValue = std::integral<T> || std::floating_point<T>;

    // Свободная шаблонная функция: вычисляет процент part от whole
    template <NumericValue T>
    [[nodiscard]] double CalculatePercent(T part, T whole)
    {
        if (whole == T{})
        {
            throw std::invalid_argument("CalculatePercent: whole must not be zero");
        }

        return 100.0 * static_cast<double>(part) / static_cast<double>(whole);
    }
} // namespace rental