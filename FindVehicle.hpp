#pragma once

#include "BaseVehicle.hpp"
#include <memory>
#include <string_view>
#include <vector>

namespace rental
{
    using VehicleFleet = std::vector<std::unique_ptr<BaseVehicle>>;

    // Поиск по модели транспорта
    inline const BaseVehicle* FindVehicle(const VehicleFleet& fleet, std::string_view model)
    {
        for (const auto& vehicle : fleet)
        {
            if (vehicle && vehicle->GetModel() == model)
            {
                return vehicle.get();
            }
        }
        return nullptr;
    }

    // Поиск по инвентарному номеру
    inline const BaseVehicle* FindVehicle(const VehicleFleet& fleet, int inventoryNumber)
    {
        for (const auto& vehicle : fleet)
        {
            if (vehicle && vehicle->GetInventoryNumber() == inventoryNumber)
            {
                return vehicle.get();
            }
        }
        return nullptr;
    }
} // namespace rental