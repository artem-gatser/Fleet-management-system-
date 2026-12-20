#pragma once

#include "base_vehicle.hpp"

#include <algorithm>
#include <memory>
#include <span>
#include <string_view>

namespace rental
{

    // Статический полиморфизм (перегрузка функций, ЛР 6) + std::span и std::ranges (ЛР 7).
    // Поиск транспортного средства по уникальному инвентарному номеру.
    [[nodiscard]] inline std::shared_ptr<BaseVehicle> FindVehicle(
        std::span<const std::shared_ptr<BaseVehicle>> fleet, int inventoryNumber)
    {
        const auto it = std::ranges::find_if(fleet, [inventoryNumber](const auto& vehicle) {
            return vehicle && vehicle->GetInventoryNumber() == inventoryNumber;
            });

        return (it != fleet.end()) ? *it : nullptr;
    }

    // Перегрузка: поиск первого транспортного средства по названию модели.
    [[nodiscard]] inline std::shared_ptr<BaseVehicle> FindVehicle(
        std::span<const std::shared_ptr<BaseVehicle>> fleet, std::string_view model)
    {
        const auto it = std::ranges::find_if(fleet, [model](const auto& vehicle) {
            return vehicle && vehicle->GetModel() == model;
            });

        return (it != fleet.end()) ? *it : nullptr;
    }

} // namespace rental