#pragma once

#include <array>
#include <cstddef>
#include <list>
#include <map>
#include <memory>
#include <span>
#include <string>
#include <vector>

#include "BaseVehicle.hpp"
#include "Money.hpp"

namespace rental
{
    enum class VehicleCategory
    {
        eEconomy,
        eBusiness,
        eCargo
    };

    inline constexpr std::size_t kCategoryCount = 3;

    // Фиксированный набор тарифов за час по категориям транспорта
    inline const std::array<Money, kCategoryCount> kHourlyRates{
        Money{ 400, 0 },
        Money{ 950, 0 },
        Money{ 1600, 0 }
    };

    [[nodiscard]] inline Money HourlyRateFor(VehicleCategory category) noexcept
    {
        return kHourlyRates[static_cast<std::size_t>(category)];
    }

    // Принимает любой непрерывный диапазон сумм (std::vector, std::array или их часть)
    [[nodiscard]] inline Money SumAmounts(std::span<const Money> amounts) noexcept
    {
        Money total{};
        for (const Money amount : amounts)
        {
            total += amount;
        }
        return total;
    }

    void RunContainersDemo(std::vector<std::unique_ptr<BaseVehicle>>& fleet);
} // namespace rental