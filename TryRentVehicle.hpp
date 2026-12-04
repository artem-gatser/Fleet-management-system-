#pragma once

#include "BaseVehicle.hpp"
#include "IRentable.hpp"
#include <cstdint>
#include <iostream>
#include <string_view>

namespace rental
{
    // Функция получает объект как BaseVehicle& и проверяет в runtime, реализует ли он IRentable
    inline void TryRentVehicle(BaseVehicle& vehicle, std::string_view renterName, std::uint32_t experienceYears)
    {
        // dynamic_cast к указателю возвращает nullptr, если объект не реализует IRentable
        if (auto* rentable = dynamic_cast<IRentable*>(&vehicle))
        {
            if (rentable->IsAvailableForRent())
            {
                rentable->RentTo(renterName, experienceYears);
            }
            else
            {
                std::cout << "[dynamic_cast] Vehicle #" << vehicle.GetInventoryNumber()
                    << " implements IRentable, but is currently unavailable.\n";
            }
        }
        else
        {
            // Объект не реализует интерфейс IRentable (например, служебный транспорт)
            std::cout << "[dynamic_cast] Vehicle #" << vehicle.GetInventoryNumber()
                << " (" << vehicle.GetModel() << ") cannot be rented (no IRentable).\n";
        }
    }
} // namespace rental